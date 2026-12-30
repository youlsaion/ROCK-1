/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../web/emu/amb_web.c"

static int32_t samples_tk[512];
static int16_t stems_tk[256*EN_NST];
static int tk_block(void)
{
    int peak = 0;
    en_usb_stems = stems_tk;
    en_render(samples_tk,256,2048);
    en_usb_stems = NULL;
    for (int i=0;i<256;i++) {
        int n = stems_tk[i*EN_NST+EN_ST_PLUCK];
        if (n < 0) n = -n;
        if (n>peak) peak=n;
    }
    return peak;
}

static unsigned vocal_signature;
static unsigned trial(int expect)
{
    en_play(0); tk_block();
    en_play(1);
    unsigned fingerprint = 17;
    vocal_signature = 0;
    int count = 0, peak = 0, voiced_blocks = 0, joined = 0, previous = 0;
    int last = en_cm_count;
    for (int i=0;i<2400;i++) {
        int p = tk_block();
        vocal_signature = vocal_signature * 131u + (unsigned)p;
        if (p>peak) peak=p;
        if (p>12) voiced_blocks++;
        if (en_cm_count != last) {
            if (count && previous>12 && p>12) joined++;
            count++;
            last = en_cm_count;
            fingerprint = fingerprint*131u + en_cm_note;
        }
        previous = p;
    }
    printf("VOX ID %d  events %d  peak %d\n",en_take_id[0],count,peak);
    if (expect) {
        assert(peak>0 && peak<32767 && count);
        /* These Verse trials must sustain vowels through real boundaries,
         * even at the quieter HUM setting. */
        printf("  active blocks %d/2400, joined %d/%d\n",voiced_blocks,joined,count-1);
        assert(voiced_blocks>1600 && joined>0);
    }
    else assert(!peak);
    return fingerprint;
}
static void mark_favorite(void)
{
    web_buttons(1u<<B_HOME); run_ms(60);
    web_buttons((1u<<B_HOME)|(1u<<B_SAVE)); run_ms(60);
    web_buttons(1u<<B_HOME); run_ms(60);
    web_buttons(0); run_ms(60);
}
static void next_favorite(int dir)
{
    web_buttons(1u<<B_HOME); run_ms(60);
    web_enc(EN_PRESET,dir); run_ms(60);
    web_buttons(0); run_ms(100);
}
static void panel_test(void)
{
    const int id = favorite_id(), tempo = proj.par[P_TEMPO], feel = proj.par[P_HUMAN];
    next_favorite(1);
    assert(favorite_id()==id && !favorite_has(id));
    knob_set(K_TAKE+TK_TONE,VOX_HUSKY);
    mark_favorite();
    assert(favorite_has(id) && ui.view==V_TEMPO);
    genre_step(1); run_ms(100);
    set_piece(3); run_ms(100);
    int other = favorite_id();
    mark_favorite();
    assert(favorite_has(other) && !project_flush());
    memset(glob.favorites,0,sizeof glob.favorites);
    glob_load();
    assert(favorite_has(id) && favorite_has(other));
    assert(take_controls[TK_TONE]==VOX_HUSKY);
    knob_set(K_TAKE+TK_TONE,VOX_FEMALE);
    next_favorite(1); assert(favorite_id()==id);
    assert(take_controls[TK_TONE]==VOX_FEMALE);
    next_favorite(-1); assert(favorite_id()==other);
    mark_favorite(); assert(!favorite_has(other));
    next_favorite(1); assert(favorite_id()==id);
    mark_favorite(); assert(!favorite_has(id));
    assert(take_controls[TK_TONE]==VOX_FEMALE);
    knob_set(K_TAKE+TK_TONE,VOX_AAH);
    glob.favorites[0] = 4;
    assert(!plat_store_save(OBJ_GLOB,&glob,GLOB_FAVORITES));
    glob.favorites[0] = 0;
    glob_load();
    assert(glob.favorites[0]==4 && !glob.voice);
    glob.sl[0] = 17;
    assert(!plat_store_save(OBJ_GLOB,&glob,GLOB_SETLIST));
    glob.sl[0] = 0;
    glob.favorites[0]=1;
    glob_load();
    assert(!glob.favorites[0] && glob.magic==GLOB_MAGIC && glob.sl[0]==17);
    assert(!plat_store_save(OBJ_GLOB,&glob,GLOB_OLD));
    glob_load();
    assert(!glob.sl[0] && !favorite_has(id));
    web_buttons(1u<<B_SEL); run_ms(60);
    web_enc(EN_K1,1); run_ms(60);
    web_buttons(0); run_ms(60);
    assert(proj.par[P_HUMAN]>feel && proj.par[P_TEMPO]==tempo);
    knob_set(P_HUMAN,feel); run_ms(60);
    puts("Favorite toggle, wrap, cross-bank recall, legacy settings and Humanize passed");
}
int main(void)
{
    setbuf(stdout,NULL);
    web_boot();
    run_ms(UI_SPLASH_MS + 3000);
    panel_test();
    assert(take_controls[TK_MODE] == TK_GENERATE);
    const uint32_t sel = 1u << B_SEL;
    assert(MIXK[18] < 0);
    web_buttons(sel); run_ms(550);
    assert(ui.shift_hint==1);
    web_buttons(0); run_ms(80);
    assert(take_controls[TK_MIX]==TK_NORMAL);
    for (int j=0; j<2; j++) {
        web_buttons(sel); run_ms(1800);
        assert(ui.shift_hint==2 && take_controls[TK_MIX]==(j ? TK_MUTE : TK_NORMAL));
        web_buttons(0); run_ms(80);
        assert(take_controls[TK_MIX]==(j ? TK_NORMAL : TK_MUTE));
    }
    /* Even a late combination after the release prompt cancels the toggle. */
    web_buttons(sel); run_ms(950);
    web_buttons(sel | (1u << B_HOME)); run_ms(80);
    web_buttons(sel); run_ms(100);
    web_buttons(0); run_ms(80);
    assert(ui.home_degrees && take_controls[TK_MIX]==TK_NORMAL);
    web_buttons(sel); run_ms(950);
    web_enc(EN_K1,1); run_ms(80);
    web_buttons(0); run_ms(80);
    assert(take_controls[TK_MIX]==TK_NORMAL);
    web_enc(EN_K1,-1); run_ms(80);
    web_buttons(sel); run_ms(950);
    web_keys(1u << WHITE_KEY[6]); run_ms(80);
    web_keys(0); run_ms(80);
    web_buttons(0); run_ms(80);
    assert(!en_song && take_controls[TK_MIX]==TK_NORMAL);
    en_song_mode(1); run_ms(80);
    assert(ui.view==V_TEMPO);
    puts("SEL tap, hold, release, HOME, knob and late section cue passed");
    /* The tab strip never swaps BASS for VOX. Jam remains accessible via ARP. */
    const int first_page[] = {V_TEMPO,V_PAD,V_DRONE,V_CMEL,V_DRUMS,V_SPACE,V_MIXER,V_SETL,V_JAM};
    for (int i=0;i<NAV_N;i++) assert(nav[i].page[0] == first_page[i]);
    assert(nav[3].n==2 && !strcmp(nav[3].tab,"VOX"));
    web_buttons(1u << B_ARP); run_ms(80);
    web_buttons(0); run_ms(80);
    assert(ui.view==V_JAM);
    set_view(V_DRBASS);
    web_enc(EN_SELECT,1); run_ms(100);
    assert(ui.view==V_CMEL && view_knob(3)==K_TAKE+TK_MIX);
    web_buttons(1u<<B_SEL);run_ms(60);web_enc(EN_SELECT,1);run_ms(100);web_buttons(0);run_ms(90);
    assert(ui.view==V_SEEDS && view_knob(0)==K_SEED_TRACK);
    for (int i=0;i<4;i++) {
        if (i) { web_enc(EN_K1,1); run_ms(100); }
        assert(ui.seed_track==i && view_knob(1)==K_TAKE+TK_VAR+i);
        assert(view_knob(2)==K_TAKE+TK_LOCK+i && view_knob(3)==K_TAKE+TK_ID+i);
    }
    int keys_var=take_controls[TK_VAR+3], bass_var=take_controls[TK_VAR+2];
    web_enc(EN_K2,1); run_ms(100);
    web_enc(EN_K3,1); run_ms(100);
    web_enc(EN_K4,1); run_ms(100);
    assert(take_controls[TK_VAR+3]>keys_var && take_controls[TK_LOCK+3] && en_take_id[3]);
    assert(take_controls[TK_VAR+2]==bass_var && !take_controls[TK_LOCK+2] && !en_take_id[2]);
    knob_set(view_knob(1),keys_var); knob_set(view_knob(2),0); knob_set(view_knob(3),0);
    knob_set(K_SEED_TRACK,0);
    web_enc(EN_SELECT,1); run_ms(100);
    assert(ui.view == V_DRUMS);
    for (int i=0;i<2;i++) { web_enc(EN_SELECT,-1); run_ms(100); }
    puts("Two VOX pages and selected track controls passed");
    assert(ui.view==V_DRONE);
    set_view(V_CMEL);
    knob_set(K_TAKE+TK_ID,321);
    run_ms(90);
    assert(en_take_id[0]==321);
    int level = take_controls[TK_LEVEL], var = take_controls[TK_VAR];
    web_buttons(sel); run_ms(60);
    web_enc(EN_K3,1); run_ms(60);
    assert(take_controls[TK_VAR]>var && take_controls[TK_LEVEL]==level);
    web_enc(EN_K1,1); run_ms(60);
    web_buttons(0); run_ms(60);
    assert(!en_take_id[0] && take_controls[TK_MODE]==TK_GENERATE && take_controls[TK_MIX]==TK_NORMAL);
    knob_set(K_TAKE+TK_VAR,var);
    set_view(V_DRBASS);
    puts("Vocal shortcuts passed");
    en_band(BAND_SONG,SONG_VERSE);
    tk_block();
    unsigned a = trial(1);
    int first = en_take_id[0];
    unsigned b = trial(1);
    assert(en_take_id[0]!=first && a!=b);
    knob_set(K_TAKE+TK_MODE,TK_SESSION);
    int second = en_take_id[0], drums = en_take_id[1];
    unsigned c = trial(1);
    assert(en_take_id[0]==second && b==c && drums!=en_take_id[1]);
    knob_set(K_TAKE+TK_LOCK+1,1);
    knob_set(K_TAKE+TK_ID,first);
    drums = en_take_id[1];
    assert(trial(1)==a && en_take_id[1]==drums);
    unsigned signatures[VOX_COUNT] = {vocal_signature};
    for (int i=1;i<VOX_COUNT;i++) {
        knob_set(K_TAKE+TK_TONE,i);
        assert(trial(1)==a);
        for (int j=0; j<i; j++) assert(vocal_signature!=signatures[j]);
        signatures[i]=vocal_signature;
    }
    en_play(0);tk_block();
    project_piece_save();
    assert(!project_flush());
    int slot = proj.piece;
    project_piece((slot+1)%10);project_apply();tk_block();
    assert(take_controls[TK_TONE]==VOX_CHOIR && take_controls[TK_MODE]==TK_GENERATE);
    knob_set(K_TAKE+TK_TONE,VOX_MALE);
    project_piece(slot);project_apply();tk_block();
    assert(take_controls[TK_TONE]==VOX_MALE && take_controls[TK_MODE]==TK_SESSION);
    genre_step(1); run_ms(100);
    assert(take_controls[TK_TONE]==VOX_MALE && take_controls[TK_MODE]==TK_GENERATE);
    genre_step(-1); run_ms(100);
    assert(take_controls[TK_TONE]==VOX_MALE && take_controls[TK_MODE]==TK_SESSION);
    knob_set(K_TAKE+TK_TONE,VOX_CHOIR);
    tk_block();
    puts("Live VOX tone survives piece, genre, favorite and saved slot changes");
    assert(take_controls[TK_MODE]==TK_SESSION && take_controls[TK_TONE]==VOX_CHOIR);
    assert(en_take_id[0]==first && en_take_id[1]==drums);
    assert(trial(1)==a);
    knob_set(K_TAKE+TK_MIX,TK_MUTE);
    trial(0);
    knob_set(K_TAKE+TK_MIX,TK_SOLO);
    trial(1);
    knob_set(K_TAKE+TK_MODE,TK_ORIGINAL);
    trial(0);
    en_play(0); tk_block();
    boot(); run_ms(UI_SPLASH_MS+300);
    assert(take_controls[TK_TONE]==VOX_CHOIR && take_controls[TK_MODE]==TK_SESSION);
    assert(en_take_id[0]==first && en_take_id[1]==drums);
    assert(take_controls[TK_LOCK+1]==1 && take_controls[TK_LOCK]==0);
    /* No piece save: the global singer overrides the stored CHOIR slot. */
    set_view(V_CMEL);
    uint16_t edits = proj.edited;
    web_enc(EN_K2,-1); run_ms(100);
    assert(take_controls[TK_TONE]==VOX_HUSKY && project_pending_globals());
    assert(proj.edited==edits);
    run_ms(5000);
    assert(!project_pending_globals());
    boot(); run_ms(UI_SPLASH_MS+300);
    assert(take_controls[TK_TONE]==VOX_HUSKY && take_controls[TK_MODE]==TK_SESSION);
    assert(take_controls[TK_LOCK+1] && en_take_id[0]==first);
    project_piece_factory(); project_apply(); tk_block();
    assert(take_controls[TK_TONE]==VOX_HUSKY);
    knob_set(K_TAKE+TK_TONE,VOX_AAH);
    run_ms(5000);
    boot(); run_ms(UI_SPLASH_MS+300);
    puts("Global VOX survives reboot without SAVE, factory slot restore and explicit AAH");
    assert(take_controls[TK_MODE]==TK_GENERATE && !en_take_id[0]);
    assert(take_controls[TK_TONE]==VOX_AAH);
    en_set(P_TEMPO,120);
    en_song_mode(1);
    en_play_count(1);
    int full = 0, continuous = 0, heard = 0;
    for (int i=0;i<60000;i++) {
        int peak = tk_block();
        if (!en_playing) continue;
        if (!full) full = en_take_id[0];
        if (en_part == PART_VERSE && peak>0) heard = 1;
        if (en_take_id[0] != full) {
            if (!continuous) {
                assert(heard && en_part==PART_INTRO);
                continuous = en_take_id[0];
                en_band(BAND_SONG, SONG_REPEAT);
            } else if (continuous!=en_take_id[0]) break;
        }
    }
    assert(continuous && continuous!=en_take_id[0] && en_part==PART_INTRO);
    puts("Automatic FULL and REPEAT take changes passed");
    puts("Take controls, variation, replay, isolated locks, stem and modes passed");
}
