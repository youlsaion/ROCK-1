/* SPDX-License-Identifier: GPL-3.0-only */
/* Advance the real audio command queue with 24 MIDI clocks per quarter. */
#include <assert.h>
#include <stdio.h>
#include "amb.h"

void en_midi_out(uint32_t st, uint32_t a, uint32_t b) { (void)st; (void)a; (void)b; }

static void clocks(int n)
{
    int32_t samples[128];
    while (n--) en_clock(EN_CLK_TICK);
    en_render(samples, 64, 4096);
}

static void bar(void)
{
    for (int i = 0; i < 16; i++) clocks(6);
}

int main(void)
{
    static const int order[] = {0,1,2,3,1,2,3,4,5,3,6,7};
    static const int length[] = {4,8,4,8,8,1,3};
    en_init();
    for (int g = 0; g < EN_NGENRE; g++) {
        en_genre(g);
        for (int i = 0; i < EN_NPIECES; i++) {
            int16_t params[P_NPARAMS];
            uint16_t pool;
            uint8_t prog[EN_PRG_LEN];
            en_piece_g(g, i, params, &pool);
            en_piece_prog_g(g, i, prog);
            en_pool(pool);
            en_set(P_ROOT, params[P_ROOT]);
            en_set(P_BL_MODE, params[P_BL_MODE]);
            en_prog(prog);
            en_regrow();
            en_clock(EN_CLK_START);
            for (int b = 0; b < 14; b++) {
                bar();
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
            for (int s = 0; s < 11; s++) {
                int p = order[s];
                for (int b = 1; b <= length[p]; b++) {
                    uint8_t chart[EN_PRG_N] = {0};
                    int duration = 0;
                    bar();
                    assert(en_playing && en_part == p && en_part_bar == b);
                    assert(en_part_next == order[s+1]);
                    assert(en_pat_now == (p == PART_OUTRO ? PART_INTRO : p));
                    int pos = en_part_chart(chart, &duration);
                    if (p == PART_VERSE) {
                        assert(pos == -1);
                        assert(i < 8 ? en_prog_pos >= 0 : en_prog_pos == -1);
                    } else {
                        assert(duration && pos == (b-1)/duration && chart[pos]);
                    }
                }
            }
            clocks(1);
            assert(!en_playing && en_bars == 64*16);
            en_song_mode(0);
            clocks(0);
        }
    }
    puts("220 pieces passed opening, loop, manual cue and 64-bar form");
}
