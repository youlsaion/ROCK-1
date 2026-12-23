/* SPDX-License-Identifier: GPL-3.0-only */
/* Advance the real audio command queue with 24 MIDI clocks per quarter. */
#include <assert.h>
#include <stdio.h>
#include "amb.h"

static int key_notes, key_attacks, single_attacks, bass_pc;
void en_midi_out(uint32_t st, uint32_t a, uint32_t b)
{
    if (st == 0x92 && b) bass_pc = (int)a % 12;
    if (st == 0x90 && b) ++key_notes;
}

static void clocks(int n)
{
    int32_t samples[128];
    while (n--) en_clock(EN_CLK_TICK);
    en_render(samples, 64, 4096);
}

static void bar(void)
{
    key_attacks = single_attacks = 0;
    for (int i = 0; i < 16; i++) {
        key_notes = 0;
        clocks(6);
        key_attacks += key_notes > 0;
        single_attacks += key_notes == 1;
    }
}

int main(void)
{
    static const int order[] = {0,1,2,3,1,2,3,7,4,5,3,6,8};
    static const int length[] = {4,8,4,8,8,1,3,16};
    int arp = 0, rhythm = 0;
    en_init();
    for (int g = 0; g < EN_NGENRE; g++) {
        en_genre(g);
        for (int i = 0; i < EN_NPIECES; i++) {
            int16_t params[P_NPARAMS];
            uint16_t pool;
            uint8_t prog[EN_PRG_LEN];
            en_piece_slot(i);
            en_piece_g(g, i, params, &pool);
            en_piece_prog_g(g, i, prog);
            int scale[12];
            assert(en_scale(pool,scale) == 7);
            for (int k=0;k<EN_PRG_N;k++) {
                int d=en_prg_get(prog,3*k,3)-1;
                if (d>=0) assert((scale[(d+4)%7]-scale[d]+12)%12 != 6);
            }
            en_pool(pool);
            en_set(P_ROOT, params[P_ROOT]);
            en_set(P_BL_MODE, params[P_BL_MODE]);
            en_prog(prog);
            en_regrow();
            en_clock(EN_CLK_START);
            for (int b = 0; b < 14; b++) {
                bar();
                if (!b) {
                    arp += single_attacks == 4;
                    rhythm += !key_attacks;
                    assert(!single_attacks || single_attacks == 4);
                }
                assert(en_part == (b < 4 ? PART_INTRO : PART_VERSE));
                assert(en_part_next == PART_VERSE);
                assert(en_part_bar == (b < 4 ? b+1 : (b-4)%8+1));
            }
            en_set(P_PATTERN, PART_CHORUS);
            clocks(0);
            assert(en_part == PART_VERSE && en_part_next == PART_CHORUS);
            bar();
            assert(en_part == PART_CHORUS && en_part_bar == 1);
            en_song_mode(1);
            en_clock(EN_CLK_START);
            for (int s = 0; s < 12; s++) {
                int p = order[s];
                for (int b = 1; b <= length[p]; b++) {
                    uint8_t chart[EN_PRG_N] = {0};
                    int duration = 0;
                    bar();
                    assert(en_playing && en_part == p && en_part_bar == b);
                    assert(en_part_next == order[s+1]);
                    int root = (en_chord_root - params[P_ROOT] + 12)%12;
                    int step = 0;
                    while (step < 7 && scale[step] != root) step++;
                    assert(step < 7 && (scale[(step+4)%7]-root+12)%12 != 6);
                    assert(en_pat_now == (p == PART_OUTRO ? PART_INTRO : p == PART_SOLO ? PART_VERSE : p));
                    int pos = en_part_chart(chart, &duration);
                    if (p == PART_VERSE) {
                        assert(pos == -1);
                        assert(i < 8 ? en_prog_pos >= 0 : en_prog_pos == -1);
                    } else {
                        assert(duration && pos == ((b-1)/duration)%4 && chart[pos]);
                    }
                }
            }
            clocks(1);
            assert(!en_playing && en_bars == 80*16);
            en_song_mode(0);
            clocks(0);
        }
    }
    assert(arp == 23 && rhythm == 51);

    /* A piece load does not restart the running transport. Try every
     * sixteenth, including the last step used by SEL + PRESETS. */
    en_genre(9);
    en_piece_slot(0);
    en_pool(EN_MODE_POOL[MODE_DORIAN]);
    en_set(P_ROOT, 4);
    en_set(P_BL_MODE, 6);
    en_set(P_HUMAN, 0);
    uint8_t intro[EN_PRG_LEN];
    en_piece_prog_g(9, 0, intro);
    en_clock(EN_CLK_START);
    for (int offset = 0; offset < 16; ++offset) {
        clocks(6 * offset);
        en_prog(intro);
        en_regrow();
        clocks(0);
        if (offset) clocks(6 * (16-offset));
        for (int i = 0; i < 4; ++i) {
            static const int roots[] = {4, 4, 9, 2};
            uint8_t chart[EN_PRG_N] = {0};
            int duration;
            key_notes = 0;
            bass_pc = -1;
            clocks(6);
            assert(bass_pc == roots[i] && key_notes > 0);
            for (int j = 1; j < 16; j++) clocks(6);
            assert(en_part == PART_INTRO && en_part_bar == i+1);
            assert(en_part_chart(chart, &duration) == i && duration == 1);
            assert(en_chord_root == roots[i]);
        }
        bar();
        assert(en_part == PART_VERSE && en_part_bar == 1);
    }
    en_play(0);
    clocks(0);
    static const int ticks[] = {16,12,12,24,20,14};
    for (int m = 0; m < 6; m++) {
        en_band(BAND_METER, m);
        en_band(BAND_SOLO, 1);
        en_clock(EN_CLK_START);
        for (int b = 0; b < 17; b++) {
            for (int k = 0; k < ticks[m]; k++) {
                clocks(6);
                assert(en_part == PART_SOLO && en_part_bar == b%16+1);
            }
        }
        en_set(P_PATTERN, PART_VERSE);
        en_band(BAND_FEEL, 1);
        en_band(BAND_CUE, LIVE_BREAK);
        for (int k = 0; k < ticks[m]; k++) clocks(6);
        assert(en_part == PART_VERSE && en_live == LIVE_BREAK && en_feel == 1);
        en_band(BAND_FEEL, 2);
        for (int k = 0; k < ticks[m]; k++) clocks(6);
        assert(!en_live && en_feel == 2);
        en_play(0);
        clocks(0);
    }
    en_band(BAND_METER, 0);
    en_band(BAND_FEEL, 0);
    en_clock(EN_CLK_START);
    for (int cue = LIVE_BREAK; cue <= LIVE_TRADE; ++cue) {
        en_band(BAND_CUE, cue);
        int n = cue == LIVE_DRUMS ? 4 : cue == LIVE_TRADE ? 8 : 1;
        for (int b = n; b; --b) {
            bass_pc = -1;
            bar();
            assert(en_live == cue && en_live_left == b);
            if (cue == LIVE_BREAK || cue == LIVE_DRUMS) assert(!key_attacks && bass_pc < 0);
            if (cue == LIVE_STOP) assert(key_attacks == 1 && bass_pc >= 0);
            if (cue == LIVE_TRADE) assert((key_attacks > 0) == (b <= 4));
        }
        bar();
        assert(!en_live);
    }
    en_song_mode(1);
    en_clock(EN_CLK_START);
    for (int b=0;b<60;b++) bar();
    assert(en_part == PART_SOLO && en_part_bar == 16);
    en_band(BAND_EXTEND,1);
    for (int b=1;b<=16;b++) {
        bar();
        assert(en_song && en_part == PART_SOLO && en_part_bar == b);
    }
    bar();
    assert(en_song && en_part == PART_BRIDGE && en_part_bar == 1);
    en_band(BAND_ENDING,1);
    for (int b=1;b<=3;b++) {
        bar();
        assert(en_part == PART_OUTRO && en_part_bar == b);
    }
    clocks(1);
    assert(!en_playing);
    puts("Factory harmony, 16-bar solo extension, Bridge return and requested ending passed");
    puts("All six meters, looped solo, feel and live cues passed");
    puts("All 16 live change offsets played all four Intro chords before Verse");
    puts("220 pieces passed opening, loop, manual cue and 80-bar form");
}
