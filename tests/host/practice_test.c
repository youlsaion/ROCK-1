/* SPDX-License-Identifier: GPL-3.0-only */
#include "amb.h"
#include <assert.h>
#include <stdio.h>

static int bass_note, starts, toms, keys;
void en_midi_out(uint32_t st, uint32_t n, uint32_t v)
{
    if (st == 0x90 && v) keys++;
    if (st == 0xfa) starts++;
    if (st == 0x92 && v) bass_note = n;
    if (st == 0x99 && v && n == 45) toms++;
}

static int audio(int frames)
{
    int32_t out[512];
    int heard = 0;
    while (frames) {
        int n = frames > 256 ? 256 : frames;
        en_render(out, n, 3072);
        for (int i = 0; i < 2*n; ++i) heard |= out[i] != 0;
        frames -= n;
    }
    return heard;
}

static void steps(int n)
{
    while (n--) {
        for (int i = 0; i < 6; ++i) en_clock(EN_CLK_TICK);
        audio(256);
    }
}

int main(void)
{
    int from[4] = {60, 64, 67, 72}, to[4], pcs[3] = {9, 0, 4};
    en_voice_lead(from, pcs, 3, to, 48, 77);
    int common = 0;
    for (int i = 0; i < 4; i++) {
        common += from[i] == to[i];
        for (int j = 0; j < i; j++) assert(to[i] != to[j]);
    }
    assert(common >= 2);

    en_init();
    en_song_mode(0); /* Check the practice groove without Song Mode's section dynamics. */
    en_set(P_TEMPO, 120);
    en_play_count(1);
    assert(audio(256) && en_count_beat == 1 && !en_playing);
    en_play(0);
    audio(256);
    assert(!en_count_beat && !en_playing && !starts);
    for (int bars = 1; bars <= 4; bars *= 2) {
        int before = starts;
        en_play_count(bars);
        for (int beat = 1; beat <= bars*4; beat++) {
            assert(audio(22050));
            assert(!en_playing && en_count_beat == beat && starts == before);
        }
        audio(1);
        assert(en_playing && !en_count_beat && starts == before+1 && en_bars == 1);
        en_play(0);
        audio(256);
    }

    static const int clicks[] = {4,3,2,4,5,7}, meter_steps[] = {16,12,12,24,20,14};
    for (int m = 0; m < 6; m++) {
        en_band(BAND_METER, m);
        en_play_count(1);
        for (int i = 1; i <= clicks[m]; ++i) {
            audio(22050 * meter_steps[m] / (4 * clicks[m]));
            assert(!en_playing && en_count_beat == i);
        }
        audio(1);
        assert(en_playing && !en_count_beat);
        en_play(0);
        audio(256);
    }
    en_band(BAND_METER, 0);
    uint8_t chart[EN_PRG_LEN];
    en_genre(9);
    en_piece_prog_g(9,0,chart);
    en_pool(EN_MODE_POOL[MODE_DORIAN]);
    en_set(P_ROOT,4);
    en_set(P_BL_MODE,6);
    en_set(P_BL_MOVE,12);
    en_set(P_HUMAN,1);
    en_set(P_SWING,0);
    en_prog(chart);
    en_regrow();
    en_play_count(4);
    audio(256);
    en_clock(EN_CLK_START);
    /* Painted Sky opens on a chord and leaves room before the Verse. */
    int attacks = 0, dyads = 0;
    for (int i = 0; i < 64; ++i) {
        keys = 0;
        steps(1);
        assert(en_playing && !en_count_beat && en_part == PART_INTRO);
        if (i == 0) assert(keys == 4);
        attacks += keys > 0;
        dyads += keys == 2;
    }
    assert(attacks == 6 && dyads == 2);
    assert(toms > 0);
    keys = 0;
    steps(1);
    assert(en_part == PART_VERSE && en_chord_root == 4);
    steps(15);
    assert(keys == 6); /* PSYROCK: opening dyad plus four singles */
    keys = 0;
    steps(15); /* bar 2, step 14: approach A from G */
    assert(keys == 5); /* second bar leaves the last single out */
    assert(bass_note % 12 == 7);
    steps(2);
    assert(en_chord_root == 9 && bass_note % 12 == 9);
    en_set(P_ROOT,5);
    audio(256);
    assert(en_chord_root == 10);
    en_play(0);
    audio(44100); /* allow external clock sync to expire */
    assert(!en_ext);
    en_song_mode(1);
    en_play_count(1);
    audio(81*88200 + 800);
    assert(!en_playing && en_count_beat == 1);
    for (int beat=2; beat<=4; ++beat) {
        audio(22050);
        assert(!en_playing && en_count_beat == beat);
    }
    audio(22050);
    assert(en_playing && !en_count_beat && en_part == PART_INTRO && en_part_bar == 1);
    en_band(BAND_SONG, SONG_REPEAT);
    audio(80*88200);
    assert(en_playing && !en_count_beat && en_part == PART_INTRO && en_part_bar == 1);
    en_band(BAND_SONG, SONG_FULL);
    en_band(BAND_COUNT, 2);
    audio(81*88200);
    assert(!en_playing && en_count_beat == 5);
    en_play(0);
    audio(2*88200);
    assert(!en_playing && !en_count_beat);
    puts("FULL count-in restart, continuous REPEAT and manual stop passed");
    puts("Count, cancel, external start, voicing, tom fill, bass pickup and transpose passed");
}
