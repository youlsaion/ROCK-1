/* SPDX-License-Identifier: GPL-3.0-only */
/* Compare the HOME preview with the actual next chord, including wraparound. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "amb.h"

void en_midi_out(uint32_t st, uint32_t a, uint32_t b) { (void)st; (void)a; (void)b; }

int main(void)
{
    int32_t buf[256];
    int total = 0;
    en_init();
    for (int g = 0; g < EN_NGENRE; g++)
    for (int piece = 8; piece <= 9; piece++)
    for (int lp = 0; lp <= 6; lp++) {
        int16_t par[P_NPARAMS];
        uint16_t pool;
        uint8_t prog[EN_PRG_LEN] = {0}, view[EN_PRG_N];
        const int len = lp ? 2 << ((lp - 1) % 3) : 4;
        en_genre(g);
        en_piece_g(g, piece, par, &pool);
        en_piece_prog_g(g, piece, prog);
        if (g == EN_GENRE_BLUES) en_prg_put(prog, EN_PRG_PLAY, 1, 0); /* opt into Walk */
        par[P_CH_LOOP] = lp;
        for (int p = 0; p < P_NPARAMS; p++) en_set(p, par[p]);
        en_pool(pool);
        en_prog(prog);
        en_regrow();
        en_set(P_PATTERN, PART_VERSE); /* Generated changes belong to Verse. */
        en_render(buf, 128, 2048);
        assert(en_prog_pos < 0);
        for (int k = 0; k < 24; k++) {
            char expected[16], actual[16];
            int pc[4], pos = en_walk_view(view);
            assert(pos == (lp ? k % len : 0));
            for (int j = 0; j < EN_PRG_N; j++) assert(!!view[j] == (j < len));
            int n = en_prog_chord(view[(pos + 1) % len] - 1, 0, pc);
            en_chord_name(pc, n, expected);
            en_next();
            en_render(buf, 128, 2048);
            en_live_chord(actual);
            if (strcmp(expected, actual)) {
                fprintf(stderr, "genre %d piece %d loop %d step %d expected %s got %s\n",
                        g, piece, lp, k, expected, actual);
                return 1;
            }
            total++;
        }
    }
    printf("%d chord previews matched playback\n", total);
    return 0;
}
