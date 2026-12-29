/* SPDX-License-Identifier: GPL-3.0-only */
/* Build with EN_HOST and EN_WEB. The web entry forwards CC through the same
 * platform queue and UI tick as a USB device. */
#include <assert.h>
#include "../../web/emu/amb_web.c"

static void cc(int n, int v)
{
    web_foot_cc(0,n,v);
    run_ms(50);
}
static void tap(int n)
{
    cc(n,127);
    cc(n,0);
}
int main(void)
{
    web_boot();
    run_ms(UI_SPLASH_MS + 3000);
    assert(!ui.splash && ui.start_hint && en_song && !en_playing && !en_count_beat);
    assert(view_knob(1) == K_KEY && view_knob(3) == K_SONG && en_song_pick == SONG_FULL);
    int key = sound_root();
    web_enc(EN_K2, 1);
    run_ms(60);
    assert(sound_root() == (key+1)%12);
    transpose_key(0);
    assert(sound_root() == key);
    int genre = proj.genre;
    web_select_genre((genre + 1) % EN_NGENRE);
    run_ms(500);
    assert(proj.genre != genre && en_song && !en_playing && !en_count_beat);
    int piece = proj.piece;
    web_enc(EN_PRESET, 1);
    run_ms(500);
    assert(proj.piece != piece && ui.start_hint && en_song && !en_playing && !en_count_beat);
    web_buttons(1u << B_SEL);
    run_ms(50);
    web_keys(1u << WHITE_KEY[6]);
    run_ms(50);
    web_keys(0);
    web_buttons(0);
    run_ms(100);
    assert(!en_song);
    web_enc(EN_PRESET, 1);
    run_ms(500);
    assert(!en_song && !en_playing);
    /* Start the controller checks from a fresh Painted Sky at 104 BPM. */
    ui_splash_ms = 0;
    boot();
    run_ms(3000);
    assert(proj.genre == genre && !proj.piece && ui.start_hint && !en_playing && !en_count_beat);
    web_buttons(1u << B_PLAY);
    run_ms(80);
    web_buttons(0);
    run_ms(80);
    assert(!ui.start_hint && en_song && en_count_beat);
    run_ms(2600);
    assert(en_playing && en_song && en_part == PART_INTRO);
    int mode = K_FXP + 4*FXP_MIDIIN;
    for (int i = 0; i <= 5; i++) {
        fxp_set(mode,i);
        settings_save();
        ui.min_pads = 99;
        settings_load();
        assert(ui.min_pads == i);
    }
    assert(bass_slot(P_DR_INST,6)==2);
    const int old_codes[]={0,1,2,3,4,5,7,24,25};
    for (int i=0;i<EN_NBASS;++i) {
        assert(stored_param(P_DR_INST,i)==old_codes[i]);
        assert(bass_slot(P_DR_INST,old_codes[i])==i);
        slot_t copy = proj.slot[0];
        copy.par[P_DR_INST] = i;
        pack_slot(&copy,0);
        assert(unpack_slot(0,P_NPARAMS,1,&copy));
        assert(copy.par[P_DR_INST] == i);
    }
    for (int i=8;i<24;i++) assert(bass_slot(P_DR_INST,i) < 8);
    ui.min_ch = 1;
    web_foot_cc(1,11,0);
    run_ms(50);
    assert(ui.dynamics == 50);
    cc(11,127);
    assert(ui.dynamics == 100);
    cc(11,0);
    assert(!ui.dynamics);
    cc(11,64);
    assert(ui.dynamics == 50);
    tap(80);
    assert(!en_playing && !ui.start_hint);
    tap(80);
    assert(en_count_beat);
    run_ms(2350);
    assert(en_playing);
    tap(82);
    assert(en_part_next == PART_CHORUS);
    cc(82,127);
    run_ms(620);
    cc(82,127);
    cc(82,0);
    assert(en_part_next == PART_VERSE);
    tap(83);
    assert(en_part_next == PART_SOLO);
    run_ms(2400);
    assert(en_part == PART_SOLO);
    cc(81,127);
    run_ms(605);
    cc(81,0);
    assert(en_live_queue == LIVE_BREAK || en_live == LIVE_BREAK);
    cc(80,127);
    run_ms(640);
    cc(80,0);
    assert(en_part_next == PART_OUTRO || en_part == PART_OUTRO);
    run_ms(9600);
    assert(!en_playing);
    tap(102);
    assert(en_count_beat);
    tap(102);
    assert(!en_playing && !en_count_beat);
    /* Play the final slot, stop, then browse and cancel a different count. */
    web_select_genre(EN_NGENRE-1);
    run_ms(300);
    web_enc(EN_PRESET, -1);
    run_ms(300);
    assert(proj.genre == EN_NGENRE-1 && proj.piece == NPIECES-1);
    en_play(1);
    run_ms(5500);
    assert(en_playing);
    en_play(0);
    run_ms(300);
    web_select_genre(0);
    run_ms(300);
    en_play_count(1);
    run_ms(200);
    assert(en_count_beat && !en_playing);
    en_play(0);
    run_ms(4000);
    boot();
    run_ms(500);
    assert(proj.genre == EN_NGENRE-1 && proj.piece == NPIECES-1);
    assert(ui.start_hint && en_song && !en_playing && !en_count_beat);
    glob.last_played = LAST_PLAYED_TAG + EN_NGENRE*NPIECES;
    project_globals();
    assert(!project_flush_globals());
    boot();
    run_ms(500);
    assert(proj.genre == EN_GENRE_PSYROCK && proj.piece == 0);
    /* Changing a playing piece must not count as a manual section cue. */
    en_play(1);
    run_ms(250);
    assert(en_playing && en_song);
    web_enc(EN_PRESET, 1);
    run_ms(100);
    /* FULL restarts at the new tempo after the incoming count-in. */
    assert(proj.piece == 1 && en_count_beat && !en_playing && en_song);
    for (int i = 0; i < 80 && en_count_beat; ++i) run_ms(100);
    assert(proj.piece == 1 && en_playing && en_song);
    /* The first downbeat queues a write of the last played slot. */
    for (int i = 0; i < 20 && ui.store_wait; ++i) run_ms(50);
    assert(!ui.store_wait);
    web_select_genre(0);
    run_ms(100);
    assert(!proj.genre && en_playing && en_song);
    web_buttons(1u << B_SEL);
    run_ms(40);
    web_enc(EN_PRESET, 1);
    run_ms(40);
    web_buttons(0);
    assert(ui.piece_q == 3);
    run_ms(4000);
    assert(!ui.piece_q && proj.piece == 2 && en_playing && en_song);
    for (int i = 0; i < 400 && en_part != PART_PRE; ++i) run_ms(100);
    assert(en_song && en_part == PART_PRE);
    en_set(P_PATTERN, PART_CHORUS);
    run_ms(100);
    assert(!en_song);
    web_enc(EN_PRESET, 1);
    run_ms(100);
    assert(proj.piece == 3 && en_playing && !en_song);
    ui_splash_ms = 0;
    boot();
    run_ms(100);
    assert(en_song_pick == SONG_FULL && !en_playing);
    web_enc(EN_K4, 1);
    run_ms(100);
    assert(en_song_pick == SONG_REPEAT);
    en_play_count(1);
    run_ms(3200);
    assert(en_playing);
    for (int mode = SONG_VERSE; mode <= SONG_SOLO; ++mode) {
        web_enc(EN_K4, 1);
        run_ms(4200);
        int part = mode == SONG_VERSE ? PART_VERSE : mode == SONG_CHORUS ? PART_CHORUS : PART_SOLO;
        assert(en_song_pick == mode && en_part == part && en_part_next == part);
    }
    web_enc(EN_K4, -4);
    run_ms(4200);
    assert(en_song_pick == SONG_FULL && en_song && en_part == PART_INTRO);
    puts("Foot CC, channel, held switches, ending, settings and all bass slots passed");
}
