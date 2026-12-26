/* SPDX-License-Identifier: GPL-3.0-only
 * Included by ui.c. The UI owns the event list. Only the musical clock
 * crosses from the audio thread. No allocation or flash writes in playback. */
enum { JR_HALF = 700, JR_MAX = 2*JR_HALF, JR_HELD = NKEYS*3 + MPK_N*3 };
typedef struct { uint8_t lo, hi, len, tag, key; } jr_note_t;
typedef struct {
    uint32_t magic, serial;
    uint16_t count;
    uint8_t source, personal, root, meter, tail, voices;
} jr_header_t;
typedef struct { jr_header_t h; jr_note_t note[JR_HALF]; } jr_page_t;
#define JR_MAGIC 0x314d414au
_Static_assert(sizeof(jr_page_t) <= PLAT_STORE_MAX && sizeof(jr_note_t)==5, "Jam page size");
_Static_assert(OBJ_JAM_A==30 && OBJ_JAM_B==33 && OBJ_NAMES==36 && OBJ_NOBJ==37, "Jam flash map");
static jr_page_t jr_page[2] EN_POOL;
static struct {
    jr_header_t slot[2];
    uint16_t held[JR_HELD], next, used;
    struct { uint32_t end; uint8_t vc, key; } live[JR_HELD];
    uint32_t prev, confirm_until, arm_time;
    uint8_t armed, recording, dirty, playing, muted;
    uint8_t linked, manual, wait, ready, seen, source, personal;
} jr;

static int jr_source(void) { return proj.genre*NPIECES + proj.piece; }
static int jr_match(const jr_header_t *h)
{
    return h->magic==JR_MAGIC && h->source==jr_source() && h->personal==active_song;
}
static int jr_start(const jr_note_t *n) { return n->lo + 256*n->hi; }
static int jr_duration(const jr_note_t *n) { return n->len + 256*(n->tag & 63); }
static jr_note_t *jr_at(int i) { return &jr_page[i>=JR_HALF].note[i%JR_HALF]; }
static int jr_object(int slot) { return slot ? OBJ_JAM_B : OBJ_JAM_A; }
static int jr_header_ok(const jr_header_t *h)
{
    return h->magic==JR_MAGIC && h->source<SONG_BASE && h->personal<=SONG_COUNT &&
        h->root<12 && h->meter<6 && h->tail<2 && h->count<=JR_MAX && h->voices<8;
}
static int jr_valid(int obj, const uint8_t *data, uint32_t len)
{
    jr_header_t h;
    if (len==sizeof h && (obj-OBJ_JAM_A)%3==0) {
        memcpy(&h,data,sizeof h);
        return jr_header_ok(&h) && !h.count;
    }
    if (len!=sizeof(jr_page_t)) return 0;
    memcpy(&h,data,sizeof h);
    int part=(obj-OBJ_JAM_A)%3;
    if (!jr_header_ok(&h) || (part && part!=1+h.tail)) return 0;
    int last=-1;
    for (int i=part ? JR_HALF : 0; i<h.count && i<(part ? JR_MAX : JR_HALF); ++i) {
        jr_note_t n;
        memcpy(&n,data+sizeof h+(i%JR_HALF)*sizeof n,sizeof n);
        if ((n.tag>>6)>=JAM_COUNT || !(h.voices & (1u<<(n.tag>>6))) ||
            !jr_duration(&n) || jr_start(&n)<last) return 0;
        last=jr_start(&n);
    }
    return 1;
}
static void jr_scan(void)
{
    for (int s=0;s<2;s++) {
        jr_header_t *h=&jr.slot[s];
        if (plat_store_load(jr_object(s),h,sizeof *h)!=(int)sizeof *h || !jr_header_ok(h))
            memset(h,0,sizeof *h);
    }
}
static void jr_load(void)
{
    jr.linked=jr.muted=jr.ready=0;
    memset(jr_page,0,sizeof jr_page);
    for (int s=0;s<2;s++) {
        jr_header_t *h=&jr.slot[s];
        if (!h->count || !jr_match(h)) continue;
        int obj=jr_object(s), ok=1;
        for (int j=0;j<=(h->count>JR_HALF);j++) {
            int id=obj+(j ? 1+h->tail : 0);
            int len=plat_store_load(id,&jr_page[j],sizeof(jr_page_t));
            if (!jr_valid(id,(const uint8_t *)&jr_page[j],len)) ok=0;
            for (unsigned k=0;k<sizeof *h;k++)
                if (((uint8_t *)h)[k]!=((uint8_t *)&jr_page[j].h)[k]) ok=0;
        }
        if (ok && (h->count<=JR_HALF || jr_start(jr_at(JR_HALF))>=jr_start(jr_at(JR_HALF-1)))) {
            jr.linked=s+1;
            jr.ready=1;
            return;
        }
        memset(jr_page,0,sizeof jr_page);
        say("JAM READ ERROR","CHECK BACKUP");
    }
}
/* Each slot owns three A/B objects. Alternate tails, publish head last.
 * Until the head commits the old head still points to its untouched tail. */
static int jr_save(int s)
{
    int obj=jr_object(s);
    jr_header_t *h=&jr_page[0].h;
    if (!jr.dirty || !h->count || !jr_match(h) || ui.store_wait) return 0;
    h->serial=jr.slot[s].serial+1;
    h->tail=jr.slot[s].tail^1;
    if (h->count>JR_HALF) {
        jr_page[1].h=*h;
        if (plat_store_save(obj+1+h->tail,&jr_page[1],sizeof(jr_page_t))) return 0;
    }
    if (plat_store_save(obj,&jr_page[0],sizeof(jr_page_t))) return 0;
    jr.slot[s]=*h;
    jr.linked=s+1;
    jr.dirty=0;
    return 1;
}
static void jr_off(uint32_t now)
{
    for (int i=0;i<jr.used;) {
        if (jr.live[i].end>now) { i++; continue; }
        en_note(MPK_VC[jr.live[i].vc],jr.live[i].key,0);
        jr.live[i]=jr.live[--jr.used];
    }
}
static void jr_release(int index, uint32_t now)
{
    if (!jr.held[index]) return;
    jr_note_t *n=jr_at(jr.held[index]-1);
    int d=(int)now-jr_start(n);
    d=d<1 ? 1 : d>16383 ? 16383 : d;
    n->len=(uint8_t)d;
    n->tag=(n->tag & 192) | (d>>8);
    jr.held[index]=0;
}
static void jr_finish(uint32_t now)
{
    for (int i=0;i<JR_HELD;i++) jr_release(i,now);
    jr.recording=jr.armed=0;
    jr.dirty=jr_page[0].h.count!=0;
    jr.wait=en_playing;
    jr.ready=jr.dirty;
    if (!jr.dirty) jr_load();
    if (jr_page[0].h.count == JR_MAX) say("JAM FULL","PLAY ON / TAP SAVE");
    else say(jr.dirty ? "TAKE READY" : "NO NOTES",jr.dirty ? "TAP SAVE" : 0);
}
static void jr_down(int index,int vc,int key,int accent)
{
    jr_header_t *h=&jr_page[0].h;
    /* Keys are polled before jr_tick on the first downbeat. */
    if (jr.armed && en_playing) { jr.armed=0; jr.recording=1; }
    if (!jr.recording || !en_playing || !jr_match(h)) return;
    uint32_t now=en_jam_tick;
    if (now<jr.prev || now>=65535 || h->count>=JR_MAX) return;
    jr_note_t *n=jr_at(h->count++);
    *n=(jr_note_t){(uint8_t)now,(uint8_t)(now>>8),1,(uint8_t)(vc<<6),(uint8_t)(key | (accent<<7))};
    jr.held[index]=h->count;
    h->voices |= 1u<<vc;
    if (h->count==JR_MAX) say("JAM FULL","RELEASE KEYS");
}
static void jr_record(void)
{
    if (jr.recording || jr.armed) { jr_finish(en_jam_tick); return; }
    if (en_loop_a) { say("CLEAR A-B FIRST","SEL + BLACK 3"); return; }
    if (ui.keys || ui.store_wait || en_ext) { say("JAM REC","RELEASE / WAIT"); return; }
    if (jr.dirty && (!jr.confirm_until || (int32_t)(plat_ms()-jr.confirm_until)>=0)) {
        jr.confirm_until=plat_ms()+1800;
        say("REPLACE TAKE?","REC AGAIN");
        return;
    }
    jr.confirm_until=0;
    jr_off(~0u);
    jr.linked=0;
    for (int s=0;s<2;s++) if (jr.slot[s].count && jr_match(&jr.slot[s])) jr.linked=s+1;
    jr.playing=jr.ready=jr.dirty=jr.muted=jr.wait=0;
    memset(jr_page,0,sizeof jr_page);
    jr_page[0].h=(jr_header_t){JR_MAGIC,0,0,jr_source(),active_song,proj.par[P_ROOT],en_meter,0,0};
    jr.prev=en_playing ? en_jam_tick : 0;
    jr.recording=en_playing;
    jr.armed=!en_playing;
    jr.arm_time=plat_ms();
    if (jr.armed && !en_count_beat) { en_seed(plat_ms()); en_play_count(ui.count_bars); }
    say("JAM REC",jr.armed ? "ARMED" : "RECORDING");
}
static void jr_tick(void)
{
    jr_header_t *h=&jr_page[0].h;
    uint32_t now=en_jam_tick;
    int changed=!jr.seen || jr.source!=jr_source() || jr.personal!=active_song;
    int wrap=en_playing && now<jr.prev;
    if (jr.armed && en_playing) { jr.armed=0; jr.recording=1; }
    if ((jr.recording || jr.armed) && (changed || ui.view!=V_JAM || wrap ||
        (jr.recording && (!en_playing || now>=65535)) ||
        (jr.armed && !en_count_beat && plat_ms()-jr.arm_time>200u))) {
        jr_finish(wrap || changed ? jr.prev+1 : now);
    }
    if (jr.recording && h->count==JR_MAX && !ui.keys) jr_finish(now);
    if (changed || wrap || !en_playing || jr.muted || jr.recording) {
        jr_off(~0u);
        jr.playing=jr.next=0;
        if (wrap || !en_playing || changed) jr.wait=0;
    }
    if (changed) {
        jr.seen=1; jr.source=jr_source(); jr.personal=active_song;
        jr.confirm_until=0;
        if (!jr.dirty && !jr.armed && !jr.recording) jr_load();
    }
    jr.prev=jr.armed ? 0 : now;
    int run=jr.ready && jr_match(h) && !jr.muted && !jr.wait && h->meter==en_meter;
    if (!run && jr.playing) { jr_off(~0u); jr.playing=jr.next=0; }
    int want=ui.view==V_JAM ? 1+ui.jam_voice : 0;
    if (ui.jam_man!=want) {
        for (int i=0;i<NKEYS;i++) if (ui.jam_n[i]) jam_up(i);
        ui.jam_man=want;
    }
    int mask=want ? 1<<(want-1) : 0;
    if (run && (en_playing || en_count_beat)) mask|=h->voices;
    for (int v=0;v<JAM_COUNT;v++) if ((mask^jr.manual)&(1<<v)) {
        int on=(mask>>v)&1;
        if (v==JAM_VOX) en_vox_hand(on);
        else {
            int p=v==JAM_KEYS ? P_PAD_MAN : P_DR_MAN;
            en_set(p,on ? 1 : proj.par[p]);
        }
    }
    jr.manual=mask;
    if (!run || !en_playing) return;
    jr.playing=1;
    jr_off(now);
    int shift=(proj.par[P_ROOT]-h->root+18)%12-6;
    if ((proj.par[P_ROOT]-ui.transpose+24)%12==h->root) shift=ui.transpose;
    while (jr.next<h->count) {
        jr_note_t *n=jr_at(jr.next);
        if ((uint32_t)jr_start(n)>now) break;
        jr.next++;
        uint32_t end=jr_start(n)+jr_duration(n);
        if (jr.used==JR_HELD || end<=now) continue;
        int key=(n->key & 127)+shift, vc=n->tag>>6;
        key=key<0 ? 0 : key>127 ? 127 : key;
        jr.live[jr.used].end=end;
        jr.live[jr.used].vc=vc;
        jr.live[jr.used++].key=key;
        en_note_v(MPK_VC[vc],key,n->key & 128 ? 127 : 100);
    }
}
