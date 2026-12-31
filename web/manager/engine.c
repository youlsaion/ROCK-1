/* SPDX-License-Identifier: GPL-3.0-only
 * One isolated WASM instance per arrangement. No device writes. */
#include <stdint.h>
#define ROCK_MANAGER
static void capture_midi(uint32_t st,uint32_t a,uint32_t b);
#include "../emu/amb_web.c"
#define API __attribute__((used,visibility("default")))
static uint32_t events[524288][2], used;
static struct { uint32_t tick,part; char chord[24]; uint16_t tones,avoid; int32_t shift; } changes[2048];
static unsigned change_n;
static int overflow, capturing;
int manager_singing(void);
static int last_vox=-1;
static unsigned syllable;

static void capture_midi(uint32_t st,uint32_t a,uint32_t b)
{
    if (!capturing || (st>>4!=8 && st>>4!=9 && !(st>>4==11 && a==123))) return;
    if (used>=524288) { overflow=1; return; }
    events[used][0]=en_jam_tick;
    events[used++][1]=st|(a&127)<<8|(b&127)<<16;
}
API int valid_object(int id) { return ui_restore_valid(id,store[id],store_len[id]); }
API const char *factory_title(int src) { return en_piece_name_g(src/10,src%10); }
API int source_id(int id) { return id<SONG_BASE ? id : song_source[id-SONG_BASE]-1; }
API int starred(int src) { return favorite_has(src); }
API int set_entry(int i) { return glob.sl[i]-1; }
static int rehearsal_bpm;
API void rehearsal_tempo(int bpm) { if (bpm>=70 && bpm<=190) rehearsal_bpm=bpm; }
API int setup_song(int id)
{
    int src=source_id(id);
    if (src<0) return -1;
    if (id>=SONG_BASE) {
        ui.song_index=id-SONG_BASE;
        load_song(0);
        if (active_song!=id-SONG_BASE+1) return -1;
    } else {
        if (active_song) restore_original();
        active_song=0;
        project_set_genre(src/10);
        en_genre(src/10);
        proj.piece=src%10;
        take_with_current_voice();
        project_apply();
    }
    jr_load();
    if (take_slot(src,active_song)>=0 && !here()) return -2;
    en_set(P_MIDI,1);
    en_midi_map(0);
    en_band(BAND_METER,here() ? jr_page[0].h.meter : 0);
    en_song_mode(1); en_band(BAND_SONG,SONG_FULL);
    en_band(BAND_COUNT,0); en_band(BAND_SHUFFLE,1);
    if (rehearsal_bpm) proj.par[P_TEMPO]=rehearsal_bpm;
    en_set(P_TEMPO,proj.par[P_TEMPO]);
    static int32_t blk[512];
    en_render(blk,256,2800);
    if (here()) {
        int mask=jr_page[0].h.voices;
        if (mask&1) en_vox_hand(1);
        if (mask&2) en_set(P_PAD_MAN,1);
        if (mask&4) en_set(P_DR_MAN,1);
    }
    en_seed(37);
    en_play_count(0);
    capturing=1;
    return proj.par[P_TEMPO];
}
API int render_pass(void)
{
    static int32_t blk[512];
    for (int i=0;i<1024;i++) {
        en_render(blk,256,2800);
        int voice=manager_singing();
        if (last_vox>=0 && (!voice || syllable!=en_cm_count)) {
            capture_midi(0x81,last_vox,0);
            last_vox=-1;
        }
        if (voice && syllable!=en_cm_count) {
            last_vox=en_cm_note;
            capture_midi(0x91,last_vox,voice);
        }
        syllable=en_cm_count;
        if (overflow) return -1;
        if (!en_playing) return change_n ? 1 : -1;
        char chord[24]={0};
        en_live_chord(chord);
        if (!change_n || en_step_shift!=changes[change_n-1].shift || en_part!=changes[change_n-1].part ||
            strcmp(chord,changes[change_n-1].chord)) {
            if (change_n>=2048) return -1;
            changes[change_n].tick=en_jam_tick;
            changes[change_n].part=en_part;
            changes[change_n].shift=en_step_shift;
            changes[change_n].tones=en_live_tones();
            changes[change_n].avoid=solo_cautions(changes[change_n].tones);
            memcpy(changes[change_n++].chord,chord,24);
        }
    }
    return 0;
}
API int time_now(void) { return en_jam_tick; }
API int meter_id(void) { return en_meter; }
API const char *root_name(void) { return EN_NOTE_NAME[proj.par[P_ROOT]]; }
API const char *display_note(unsigned pc) { return song_spelling()[pc%12]; }
API const char *mode_label(void) { return mode_name(); }
API void *event_data(void) { return events; }
API int event_count(void) { return used; }
API void *change_data(void) { return changes; }
API int change_count(void) { return change_n; }
API int change_stride(void) { return sizeof changes[0]; }
API int guide_root(void) { return sound_root(); }
API int guide_pool(void) { return solo_pool(); }
API int song_pool(void) { return pool_abs(); }
API int guide_pattern(void) { return solo_pattern(); }
API int guide_minor(void) { return solo_minor(); }
API int guide_blue(void) { return solo_blue_note(); }
API int guide_fret(void) { return solo_fret(); }
API int guide_window(void) { return solo_window(); }
API const char *guide_mode(void) {
    if (proj.pool!=EN_MODE_POOL[proj.par[P_MODE]]) return "Custom";
    if (proj.par[P_MODE]==MODE_MIXOLYDIAN) return "Mixolydian";
    if (proj.par[P_MODE]==MODE_PENT_MIN) return "Minor pentatonic";
    if (proj.par[P_MODE]==MODE_PENT_MAJ) return "Major pentatonic";
    return mode_name();
}
API int shift_jam(void) { return here() ? (proj.par[P_ROOT]-jr_page[0].h.root+18)%12-6 : 0; }

API int bass_octave(void) { return proj.par[P_BASSOCT]+proj.par[P_OCT]; }

/* Stream stereo in the same 256-frame blocks as the export pass. The
 * manager has no UI clock, so dispatch the saved keys on the engine clock. */
static float pcm[2][8192];
API float *preview_channel(int side) { return pcm[side]; }
API void preview_render(void)
{
    static int32_t block[512];
    static uint32_t tail_frames, last_tick;
    capturing=0;
    for (int offset=0;offset<8192;offset+=256) {
        if (here()) {
            if (en_playing) last_tick=en_jam_tick;
            uint32_t now=last_tick+(uint32_t)(tail_frames*(double)proj.par[P_TEMPO]*96/(60*EN_SR));
            if (!en_playing) tail_frames+=256;
            jr_off(now);
            while (jr.next<jr_page[0].h.count) {
                jr_note_t *n=jr_at(jr.next);
                if ((uint32_t)jr_time(jr.next)>now) break;
                jr.next++;
                uint32_t end=jr_time(jr.next-1)+jr_duration(n);
                if (jr.used==JR_HELD || end<=now) continue;
                int key=(n->key&127)+shift_jam(), vc=n->tag>>6;
                key=key<0?0:key>127?127:key;
                jr.live[jr.used].end=end;
                jr.live[jr.used].vc=vc;
                jr.live[jr.used++].key=key;
                en_note_v(MPK_VC[vc],key,n->key&128?127:100);
            }
        }
        en_render(block,256,2800);
        for (int i=0;i<256;i++) {
            pcm[0][offset+i]=block[2*i]/8388608.0f;
            pcm[1][offset+i]=block[2*i+1]/8388608.0f;
        }
    }
}

/* Drafts use an isolated M01 bank. Never edit the connected library in WASM. */
static uint8_t draft[CS_SIZE];
API uint8_t *draft_data(void) { return draft; }
API int draft_size(void) { return CS_SIZE; }
API int bank_size(void) { return SONG_ORIGINAL; }
API int order_byte(int i) { return i>=0&&i<12 ? 10+(i<6?REC_CML1+i:REC_CML2+i-6) : -1; }
API int form_length(int p) { return (unsigned)p<PART_END ? en_form_length(p) : 0; }
API int form_bars(void) { return en_form_bars(); }
API int chart_span(int p) { return (unsigned)p<PART_END ? en_chart_span(p) : 0; }
API int section_length(int p) { return (unsigned)p<PART_END ? en_part_length(p) : 0; }
API int section_default(int p,int bar) { return en_section_default(p,bar); }
API int row_size(void) { return sizeof(song_row_t); }
API void *empty_bank(int bank) { return song_read(bank) ? &song_bank : 0; }
API void *draft_default(int src)
{
    if ((unsigned)src>=SONG_BASE) return 0;
    memset(draft,0,sizeof draft);
    int g=src/NPIECES, i=src%NPIECES;
    en_piece_g(g,i,song_slot.par,&song_slot.pool);
    en_piece_prog_g(g,i,song_slot.prg);
    draft[0]=src;
    for (unsigned j=0;j<sizeof cs_param;j++) draft[1+j]=song_slot.par[cs_param[j]];
    if (draft[CS_BASS]>=6) ++draft[CS_BASS];
    for (unsigned j=0;j<sizeof cs_extra;j++) draft[CS_LINE+j]=song_slot.par[cs_extra[j]];
    draft[CS_SING]=1; draft[CS_LEVEL]=57;
    draft[CS_TONE]=(src&1) ? VOX_FEMALE : VOX_MALE;
    wr16(draft+CS_SEED,37);
    for (int j=0;j<8;j++) {
        int d=en_prg_get(song_slot.prg,3*j,3);
        if (draft[CS_MODE]>=MODE_PENT_MAJ && d>5) d=(d-1)%5+1;
        draft[CS_DEG+j]=d;
        draft[CS_BARS+j]=en_prg_get(song_slot.prg,24+2*j,2);
    }
    return draft;
}
API void *draft_pack(void)
{
    if (!song_read(0) || !compose_row(draft,&song_bank.row[0])) return 0;
    return &song_bank;
}
API const char *draft_label(int field,int i)
{
    static char b[40];
    if (field==CS_LINE) {
        if (i>en_param_info(P_BL_MODE)->hi) return 0;
        en_param_text(P_BL_MODE,i,b);
        return b;
    }
    if (field==CS_BASS) i=draft_bass(i);
    if (field==CS_TONE) return i<VOX_COUNT ? take_tone[i] : 0;
    if (field==CS_KIND) return i<EN_NCHORD ? EN_CHORD_NAME[i] : 0;
    if (field<1 || field>(int)sizeof cs_param || i>en_param_info(cs_param[field-1])->hi) return 0;
    en_param_text(cs_param[field-1],i,b);
    return b;
}
API const char *draft_chord(int d,int k)
{
    static char b[32];
    return pg_name(d,k,b);
}
API int draft_pitch(int d,int k,int ix)
{
    int pcs[4],n=en_prog_chord(d-1,k,pcs);
    return ix<n ? pcs[ix] : -1;
}

/* Keep the exact original bytes, including the step sequencer, split kits,
 * custom pool, per-part seed locks and parameters with no Studio control. */
static song_row_t original_row;
static uint8_t varbuf[EN_VAR_BYTES];
API void *variant_buffer(void) { return varbuf; }
API int variant_apply(void) { return variant_io(song_bank.row[0].rec,varbuf,1); }
API void preview_shift(int shift) { en_step_shift=shift; }
API void *edit_buffer(void) { return &original_row; }
API int edit_source(int id)
{
    if (id<0 || id>=SONG_BASE+SONG_COUNT) return 0;
    if (id>=SONG_BASE) {
        int i=id-SONG_BASE;
        if (!song_read(i/SONG_ROWS)) return 0;
        original_row=song_bank.row[i%SONG_ROWS];
    } else {
        proj.genre=id/NPIECES;
        image_load(proj.genre);
        slot_t *s=&proj.slot[id%NPIECES];
        original_row.source=id+1;
        memcpy(original_row.prg,s->prg,EN_PRG_LEN);
        memcpy(original_row.prk,s->prk,EN_PRK_LEN);
        pack_record(s,original_row.rec);
    }
    return edit_row_valid(&original_row);
}
static uint8_t initial[CS_SIZE];
API int edit_decode(int global_voice)
{
    song_row_t *r=&original_row;
    if (!edit_row_valid(r) || !variant_io(r->rec,varbuf,0)) return 0;
    draft[0]=r->source-1;
    for (unsigned j=0;j<sizeof cs_param;j++) draft[1+j]=song_slot.par[cs_param[j]];
    if (draft[CS_BASS]>=6) ++draft[CS_BASS];
    for (unsigned j=0;j<sizeof cs_extra;j++) draft[CS_LINE+j]=song_slot.par[cs_extra[j]];
    take_read(song_slot.acl);
    draft[CS_TONE]=!(r->prg[5]&128) && global_voice>0 && global_voice<=VOX_COUNT ?
        global_voice-1 : take_controls[TK_TONE];
    draft[CS_SING]=take_controls[TK_MODE]!=TK_ORIGINAL && take_controls[TK_MIX]!=TK_MUTE;
    draft[CS_LEVEL]=take_controls[TK_LEVEL];
    wr16(draft+CS_SEED,take_controls[TK_ID]);
    unsigned types=rd16(r->prk) | ((unsigned)r->prk[2]<<16);
    for (int j=0;j<8;j++) {
        draft[CS_DEG+j]=en_prg_get(r->prg,j*3,3);
        draft[CS_KIND+j]=(types>>(3*j))&7;
        draft[CS_BARS+j]=en_prg_get(r->prg,24+j*2,2);
    }
    memcpy(initial,draft,CS_SIZE);
    return 1;
}
API int edit_voice(void) { return glob.voice; }
API void *edit_pack(void)
{
    if (initial[0]!=draft[0] || !song_read(0)) return 0;
    song_row_t *r=&song_bank.row[0];
    *r=original_row;
    uint8_t *params=r->rec+REC_PAR;
    for (int j=0;j<(int)(sizeof cs_param+sizeof cs_extra);j++) {
        int x=j<(int)sizeof cs_param?1+j:CS_LINE+j-sizeof cs_param;
        if (draft[x]==initial[x]) continue;
        int p=x>=CS_LINE?cs_extra[x-CS_LINE]:cs_param[x-1], v=draft[x];
        if (p==P_DR_INST) v=draft_bass(v);
        if (clamp_par(p,v)!=v) return 0;
        params[p]=stored_param(p,v);
        if (x==CS_MODE) wr16(r->rec,EN_MODE_POOL[v]);
        if (x==CS_KIT) params[P_KIT_SNARE]=params[P_KIT_HAT]=params[P_KIT_PERC]=v;
    }
    unsigned types=0;
    int edited=0;
    for (int j=0;j<8;j++) {
        int d=draft[CS_DEG+j],k=draft[CS_KIND+j],b=draft[CS_BARS+j];
        if (d>7 || k>7 || b>3) return 0;
        if (d!=initial[CS_DEG+j] || k!=initial[CS_KIND+j] || b!=initial[CS_BARS+j]) edited=1;
        en_prg_put(r->prg,3*j,3,d);
        en_prg_put(r->prg,24+2*j,2,b);
        types|=(unsigned)k<<(3*j);
    }
    if (edited) {
        if (!draft[CS_DEG]) return 0;
        r->prg[5]|=1;
        for (int j=0;j<3;j++) r->prk[j]=types>>(8*j);
    }
    unsigned seed=rd16(draft+CS_SEED);
    if (seed>9999 || draft[CS_TONE]>=VOX_COUNT || draft[CS_LEVEL]>100 || draft[CS_SING]>1) return 0;
    uint8_t *a=r->rec+REC_ACL;
    for (int j=CS_TONE;j<CS_DEG;j++) if (draft[j]!=initial[j]) {
        if (a[0]!=0xd7 || a[1]!=0x51) {
            memset(a,0,18); a[0]=0xd7;a[1]=0x51;a[2]=TK_GENERATE;
            a[3]=initial[CS_TONE];a[4]=initial[CS_LEVEL];
            a[5]=75;a[6]=25;a[7]=30;a[8]=25;
        }
        if (draft[CS_TONE]!=initial[CS_TONE]) { a[3]=draft[CS_TONE];r->prg[5]|=128; }
        a[4]=draft[CS_LEVEL];
        if (draft[CS_SING]!=initial[CS_SING]) {
            if (!a[2]) a[2]=TK_GENERATE;
            a[9]=(a[9]&15) | (draft[CS_SING]?0:TK_MUTE<<4);
        }
        if (seed!=rd16(initial+CS_SEED)) {
            if (!seed) return 0;
            for (int i=0;i<4;i++) wr16(a+10+2*i,1+(seed-1+2017*i)%9999);
            a[9]|=15;
        }
        break;
    }
    return &song_bank;
}
