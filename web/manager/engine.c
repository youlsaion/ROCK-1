/* SPDX-License-Identifier: GPL-3.0-only
 * One isolated WASM instance per arrangement. No device writes. */
#include <stdint.h>
#define ROCK_MANAGER
static void capture_midi(uint32_t st,uint32_t a,uint32_t b);
#include "../emu/amb_web.c"
#define API __attribute__((used,visibility("default")))
static uint32_t events[65536][2], used;
static struct { uint32_t tick,part; char chord[24]; uint16_t tones,avoid; } changes[2048];
static unsigned change_n;
static int overflow, capturing;
int manager_singing(void);
static int last_vox=-1;
static unsigned syllable;

static void capture_midi(uint32_t st,uint32_t a,uint32_t b)
{
    if (!capturing || (st>>4!=8 && st>>4!=9 && !(st>>4==11 && a==123))) return;
    if (used>=65536) { overflow=1; return; }
    events[used][0]=en_jam_tick;
    events[used++][1]=st|(a&127)<<8|(b&127)<<16;
}
API int valid_object(int id) { return ui_restore_valid(id,store[id],store_len[id]); }
API const char *factory_title(int src) { return en_piece_name_g(src/10,src%10); }
API int source_id(int id) { return id<SONG_BASE ? id : song_source[id-SONG_BASE]-1; }
API int starred(int src) { return favorite_has(src); }
API int set_entry(int i) { return glob.sl[i]-1; }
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
        if (!change_n || en_part!=changes[change_n-1].part ||
            strcmp(chord,changes[change_n-1].chord)) {
            if (change_n>=2048) return -1;
            changes[change_n].tick=en_jam_tick;
            changes[change_n].part=en_part;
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
                if ((uint32_t)jr_start(n)>now) break;
                jr.next++;
                uint32_t end=jr_start(n)+jr_duration(n);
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
