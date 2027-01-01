/* SPDX-License-Identifier: GPL-3.0-only
 * Songs own their performances. The two physical take slots are private. */
enum { LIB_LOAD=1, LIB_MENU, LIB_COPY, LIB_FULL, LIB_NAME, LIB_ASK, LIB_RECENT };
enum { ACT_COPY, ACT_LOAD, ACT_NAME, ACT_RELOAD, ACT_DELETE, ACT_FACTORY, ACT_RECENT, ACT_COUNT };
static const char *const actions[]={"Save As","My Songs","Rename","Reload","Delete JAM","Restore Original","Recently Played"};
enum { NAME_LEN=12 };
static struct {
    uint32_t magic;
    char title[SONG_BASE+SONG_COUNT][NAME_LEN+1];
} names;
_Static_assert(sizeof names<=PLAT_STORE_MAX, "song name table");
#define NAMES_MAGIC 0x314d414eu
static struct {
    uint8_t action, cursor, replace, queued, take, source, personal;
    char draft[NAME_LEN+1];
} manager;
static int name_valid(const uint8_t *b, unsigned n)
{
    if (n!=sizeof names || rd32(b)!=NAMES_MAGIC) return 0;
    for (unsigned j=0;j<SONG_BASE+SONG_COUNT;j++) {
        const uint8_t *t=b+4+j*(NAME_LEN+1);
        for (int i=0;i<NAME_LEN;i++) if (t[i] && (t[i]<32 || t[i]>126)) return 0;
        if (t[NAME_LEN]) return 0;
    }
    return 1;
}
static void manager_init(void)
{
    memset(&manager,0,sizeof manager);
    int len=plat_store_load(OBJ_NAMES,&names,sizeof names);
    if (!name_valid((const uint8_t *)&names,len)) {
        memset(&names,0,sizeof names);
        names.magic=NAMES_MAGIC;
    }
}
static int title_id(int src,int m) { return m ? SONG_BASE+m-1 : src; }
static const char *song_title(int src,int m)
{
    const char *name=names.title[title_id(src,m)];
    return *name ? name : en_piece_name_g(src/NPIECES,src%NPIECES);
}
/* Only change the RAM copy after the journal commits. A PC must read the
 * current names before sending edits. Reject races with local edits. */
static uint32_t title_revision;
uint32_t ui_title_revision(void) { return title_revision; }
int ui_sync_names(const uint8_t *data, uint32_t len, uint32_t revision)
{
    if (revision!=title_revision) return 5;
    if (!name_valid(data,len)) return 2;
    if (ui_restore_state() || plat_store_locked() || ui.store_wait ||
        ui.song_menu==LIB_NAME || jr.recording || jr.armed || plat_usb_recording() ||
        ((en_playing || en_count_beat) && !plat_store_seamless())) return 4;
    int changed=0;
    for (unsigned i=0;i<len;i++) if (data[i]!=((const uint8_t *)&names)[i]) { changed=1; break; }
    if (changed) {
        if (plat_store_save(OBJ_NAMES,data,len)) return 3;
        memcpy(&names,data,len);
        title_revision++;
        ui.sig[0]=ui.sig[1]=ui.sig[2]=0;
        say("NAME UPDATED",song_title(jr_source(),active_song));
    }
    return 0;
}
static int set_title(int id,const char *name)
{
    char old[NAME_LEN+1], *dst=names.title[id];
    int i=0;
    while (i<=NAME_LEN && dst[i]==name[i]) { if (!dst[i]) return 1; i++; }
    memcpy(old,dst,sizeof old);
    memcpy(dst,name,sizeof old);
    if (!plat_store_save(OBJ_NAMES,&names,sizeof names)) { title_revision++; return 1; }
    memcpy(dst,old,sizeof old);
    return 0;
}
static int take_slot(int src,int m)
{
    for (int i=0;i<2;i++)
        if (jr.slot[i].count && jr.slot[i].personal==m && (m || jr.slot[i].source==src)) return i;
    return -1;
}
static int here(void) { return jr.ready && jr_match(&jr_page[0].h); }
static int live_set(void)
{
    return (sl_play() || (shuffle.active && shuffle.scope==4)) && ui.sl_pos<SL_N && glob.sl[ui.sl_pos]==sl_id();
}
static int erase_take(int s)
{
    if (s<0) return 1;
    /* A tombstone is a full, valid page. Don't touch the working take. */
    static jr_header_t empty;
    empty.magic=JR_MAGIC;
    if (plat_store_save(jr_object(s),&empty,sizeof empty)) return 0;
    jr.slot[s]=empty;
    return 1;
}
#include "compose.inc"

static int free_song(void)
{
    for (int i=0;i<SONG_COUNT;i++)
        if (!song_source[i] && take_slot(0,i+1)<0) return i;
    return -1;
}
static void finish_my_save(void)
{
    int dst=manager.queued, slot=manager.take-1, src=jr_source();
    int changed=dst!=active_song, old=take_slot(src,dst), with=here();
    manager.queued=0;
    if (src!=manager.source || active_song!=manager.personal ||
        (jr.dirty && !with) || (with && (changed || jr.dirty) && slot<0)) {
        say("SONG CHANGED","SAVE AGAIN"); return;
    }
    /* SAVE AS over a different arrangement invalidates its set entries.
     * Persist the unlink first, so a power loss cannot redirect a live cue. */
    if (changed && song_source[dst-1]) {
        glob_t next=glob;
        for (int i=0;i<SL_N;i++) if (next.sl[i]==SONG_BASE+dst) {
            next.sl[i]=0;
            next.wait[i/8]&=~(1u<<(i%8));
        }
        if (live_diff(next.sl,glob.sl,SL_N)) {
            if (plat_store_save(OBJ_GLOB,&next,sizeof next)) { say("SAVE FAILED","SET LIST"); return; }
            glob=next; ui.sl_pos=sl_find(); ui.sl_q=0;
        }
    }
    if (!song_stage(dst-1) || song_commit()) {
        pending_song=0; say("SAVE FAILED","CHECK MY SONGS"); return;
    }
    int renamed=1;
    if (changed) {
        renamed=set_title(title_id(src,dst),names.title[title_id(src,active_song)]);
        if (!active_song) restore_original();
        active_song=dst;
        jr.personal=dst;
    }
    song_dirty=0;
    if (shuffle.patched)
        for (unsigned j=0;j<sizeof shuffle_param;j++)
            shuffle.before[j]=proj.par[shuffle_param[j]];
    remember_played();
    if (with && changed) {
        jr_page[0].h.personal=dst;
        jr.dirty=1;
    }
    int failed=project_flush();
    if (with && jr.dirty && !jr_save(slot)) { say("SONG SAVED","RETRY JAM SAVE"); return; }
    if (!with && changed && old>=0 && !erase_take(old)) {
        say("SONG SAVED","CHECK OLD JAM"); return;
    }
    char msg[]="SAVED M00";
    msg[7]+=(char)(dst/10); msg[8]+=(char)(dst%10);
    say(msg,!renamed ? "CHECK NAME" : failed ? "CHECK SETTINGS" : song_title(src,dst));
}
static void queue_my_save(int slot)
{
    manager.queued=ui.song_index+1;
    manager.take=slot+1;
    if (en_playing && !plat_store_seamless()) {
        en_hush(1);
        ui.store_kind=5; ui.store_wait=1; ui.store_t=plat_ms();
        say("STORING",0);
    } else finish_my_save();
}
static void save_request(int copy)
{
    if (manager.queued || ui.store_wait || pending_song) { say("STORE BUSY","TRY AGAIN"); return; }
    if ((jr.recording || jr.armed) && ui.keys) { say("RELEASE KEYS","SAVE AGAIN"); return; }
    if (jr.recording || jr.armed) jr_finish(en_jam_tick);
    if (jr.dirty && !here()) {
        say("SAVE JAM ON",song_title(jr_page[0].h.source,jr_page[0].h.personal)); return;
    }
    if (!copy) {
        int index=active_song ? active_song-1 : free_song();
        if (index<0) { say("MY SONGS FULL","HOLD SAVE: SAVE AS"); return; }
        ui.song_index=index;
    }
    manager.source=jr_source();
    manager.personal=active_song;
    int dst=ui.song_index+1;
    int slot=take_slot(jr_source(),dst);
    /* Promote a legacy take in its own physical slot. Personal Save As
       keeps the original M slot and its independent take. */
    if (here() && !active_song && slot<0) slot=take_slot(jr_source(),0);
    if (here() && (dst!=active_song || jr.dirty) && slot<0) {
        if (!jr.slot[0].count) slot=0;
        else if (!jr.slot[1].count) slot=1;
        else {
            if (ui.keys) { say("RELEASE KEYS","SAVE AGAIN"); return; }
            manager.replace=take_slot(jr_source(),active_song)==0;
            ui.song_menu=LIB_FULL;
            ui.song_confirm=0;
            ui.msg_until=0;
            return;
        }
    }
    queue_my_save(slot);
}
static void manager_open(int action)
{
    if (en_playing || en_count_beat || ui.store_wait || jr.recording || jr.armed || ui.keys) {
        say("SONG MANAGER","STOP / RELEASE KEYS"); return;
    }
    ui.fx_menu=ui.fx_page=ui.fx_open_t=0;
    ui.song_menu=LIB_MENU;
    manager.action=action;
    ui.song_confirm=0;
    ui.msg_until=0;
}
static void manager_select(void)
{
    int a=manager.action;
    ui.song_confirm=0;
    if (a==ACT_RECENT) { ui.song_index=0; ui.song_menu=LIB_RECENT; return; }
    if (a==ACT_LOAD || a==ACT_COPY) {
        ui.song_index=active_song ? active_song-1 : 0;
        if (a==ACT_COPY && free_song()>=0) ui.song_index=free_song();
        ui.song_menu=a==ACT_COPY ? LIB_COPY : LIB_LOAD;
    } else if (a==ACT_NAME) {
        manager.cursor=0;
        const char *name=song_title(jr_source(),active_song);
        for (int i=0;i<NAME_LEN;i++) manager.draft[i]=*name ? *name++ : ' ';
        manager.draft[NAME_LEN]=0;
        ui.song_menu=LIB_NAME;
    } else if (a==ACT_FACTORY && active_song) {
        ui.song_menu=0; say("MY SONGS","USE RELOAD");
    } else if (a==ACT_DELETE && !jr.dirty && !here()) {
        ui.song_menu=0; say("NO JAM",0);
    } else ui.song_menu=LIB_ASK;
}

static void load_song(int reload)
{
    int index=reload ? active_song-1 : ui.song_index;
    uint16_t tone=(proj.prg[5]&128) && glob.voice ? glob.voice-1 : take_controls[TK_TONE];
    if (index<0) { restore_original(); take(proj.piece); }
    else {
        if (!song_decode(index)) { say("LOAD FAILED","CHECK BANK"); return; }
        int src=song_source[index]-1;
        if (!active_song) restore_original();
        if (src/NPIECES!=proj.genre) {
            project_set_genre(src/NPIECES);
            en_genre(proj.genre);
            genre_fx(proj.genre);
        }
        proj.piece=src%NPIECES;
        active_song=index+1;
        take_from(&song_slot);
    }
    if (!active_song || !(proj.prg[5]&128)) take_controls[TK_TONE]=tone;
    ui.key_on=ui.transpose=ui.piece_q=song_dirty=0;
    project_apply(); mood_apply(); en_regrow();
    jr.dirty=jr.seen=0;
    set_view(V_TEMPO);
    say(reload ? "RELOADED" : "LOADED",song_title(jr_source(),active_song));
}
static void recent_save(const dj_recent_t *a)
{
    int slot=free_song();
    if(slot<0){say("MY SONGS FULL","NO EMPTY SLOT");return;}
    int bank=slot/SONG_ROWS, i=slot%SONG_ROWS;
    if (!song_read(bank) || song_bank.row[i].source) {say("SAVE FAILED","CHECK MY SONGS");return;}
    for(int j=0;j<SONG_ROWS;j++)
        if(song_bank.row[j].source!=song_source[bank*SONG_ROWS+j]){say("SAVE FAILED","CHECK LIBRARY");return;}
    song_bank.row[i]=a->row;
    memcpy(song_bank.charts[i],a->chart,sizeof a->chart);
    memcpy(song_bank.lengths[i],a->lengths,3);
    pending_song=slot+1;
    if(song_commit()){pending_song=0;say("SAVE FAILED",0);return;}
    char tag[4];song_tag(tag,slot+1);
    say(set_title(SONG_BASE+slot,a->title) ? "SAVED DJ TAKE" : "SAVED / NAME FAILED",tag);
}
static void song_input(uint32_t btn,uint32_t keys)
{
    uint32_t press=btn & ~ui.btn;
    ui.btn=btn; ui.btn_used|=btn; ui.keys=keys; ui.shift_keys|=keys;
    if (press) ui.act_t=plat_ms();
    int mode=ui.song_menu, d=0, k=0;
    for (int i=0;i<NE;i++) {
        int v=plat_enc(i);
        if (i==EN_SELECT) d=v;
        if (i==EN_K1) k=v;
    }
    if (d || k) { ui.turn_t=plat_ms(); ui.song_confirm=0; }
    if ((press & (1u<<B_HOME)) || (mode!=LIB_FULL && (en_playing || en_count_beat)) ||
        (mode==LIB_FULL && !here())) { ui.song_menu=0; return; }
    if (ui.store_wait || manager.queued) return;
    int save=press==(1u<<B_SAVE), play=press==(1u<<B_PLAY);
    if (mode==LIB_MENU) {
        manager.action=(manager.action+d%ACT_COUNT+ACT_COUNT)%ACT_COUNT;
        if (save || play) manager_select();
        return;
    }
    if (mode==LIB_NAME) {
        static const char abc[]=" ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_.";
        int n=sizeof abc-1;
        manager.cursor=(manager.cursor+d%NAME_LEN+NAME_LEN)%NAME_LEN;
        char *c=&manager.draft[manager.cursor];
        if (k) {
            int i=0;
            while (i<n && abc[i]!=*c) i++;
            *c=abc[(i+k%n+n)%n];
        }
        if (press==(1u<<B_EDIT)) *c=' ';
        if (save) {
            for (int i=NAME_LEN-1;i>=0 && manager.draft[i]==' ';i--) manager.draft[i]=0;
            ui.song_menu=0;
            int ok=set_title(title_id(jr_source(),active_song),manager.draft);
            say(ok ? "NAME SAVED" : "NAME FAILED",song_title(jr_source(),active_song));
        }
        return;
    }
    if (mode==LIB_FULL) {
        if (d) manager.replace^=1;
        if (play && en_playing) { en_play(0); return; }
        if (!save) return;
        if (!ui.song_confirm) { ui.song_confirm=1; return; }
        ui.song_menu=0;
        queue_my_save(manager.replace);
        return;
    }
    if (pending_song || pending || pending_knd) { ui.song_menu=0; say("STORE BUSY","TRY AGAIN"); return; }
    if (mode==LIB_RECENT) {
        if(k) dj_profile=(dj_profile+k%DJ_PROFILES+DJ_PROFILES)%DJ_PROFILES;
        if(!recent_count) return;
        ui.song_index=(ui.song_index+d%recent_count+recent_count)%recent_count;
        const dj_recent_t *a=recent_at(ui.song_index);
        int src=a->row.source-1;
        if(press==(1u<<B_GLO)){
            glob.favorites[src>>3]|=1u<<(src&7);
            project_globals(); ui.sig[1]=0;return;
        }
        if(!save && !play) return;
        ui.song_menu=0;
        if(save){recent_save(a);return;}
        if(live_busy() || en_ext){say("CHECK SONG","SAVE FIRST / CLOCK");return;}
        if(a->personal && song_source[a->personal-1]!=src+1){say("SONG CHANGED","SAVE TAKE INSTEAD");return;}
        shuffle_off();
        if(!live_load(title_id(src,a->personal))){say("LOAD FAILED",0);return;}
        set_view(V_TEMPO);shuffle_play();return;
    }
    if (mode==LIB_ASK) {
        if (!save) return;
        ui.song_menu=0;
        if (manager.action==ACT_RELOAD) load_song(1);
        else if (manager.action==ACT_FACTORY) piece_factory();
        else if (jr.dirty) { jr.dirty=0; jr_load(); say("JAM DISCARDED",0); }
        else if (erase_take(take_slot(jr_source(),active_song))) { jr_load(); say("JAM DELETED",0); }
        else say("DELETE FAILED",0);
        return;
    }
    ui.song_index=(ui.song_index+d%SONG_COUNT+SONG_COUNT)%SONG_COUNT;
    if (mode==LIB_COPY && save) {
        if ((song_source[ui.song_index] || take_slot(0,ui.song_index+1)>=0) && ui.song_confirm!=2) { ui.song_confirm=2; return; }
        ui.song_menu=0;
        save_request(1);
    } else if (mode==LIB_LOAD && play) {
        if (!song_source[ui.song_index]) { ui.song_confirm=4; return; }
        if ((current_dirty() || jr.dirty) && ui.song_confirm!=1) { ui.song_confirm=1; return; }
        ui.song_menu=0;
        load_song(0);
    }
}
