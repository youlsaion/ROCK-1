/* SPDX-License-Identifier: GPL-3.0-only */
/* Run with the same host compiler on the release and candidate. Compare stdout. */
#include "amb.h"
#include <assert.h>
#include <stdio.h>
#include <stdint.h>

void en_test_reseed(uint32_t);
void en_midi_out(uint32_t a, uint32_t b, uint32_t c) { (void)a; (void)b; (void)c; }

int main(int argc, char **argv)
{
    static int32_t pcm[512];
    int16_t params[P_NPARAMS];
    uint16_t pool;
    int audible = 0;
    en_init();
    en_test_reseed(123);
    en_piece_g(2, 0, params, &pool);
    for (int i = 0; i < P_NPARAMS; ++i) en_set(i, params[i]);
    en_pool(pool);
    en_fxs(EN_FXS_TP_WOW, 100);
    en_fxs(EN_FXS_TP_FLUT, 100);
    en_fxs(EN_FXS_FL_RATE, 100);
    en_fxs(EN_FXS_FL_FB, 77);
    en_fxs(EN_FXS_FL_MIX, 100);
    en_fx(FXB(FX_TAPE) | (argc > 1 ? 0 : FXB(FX_FLANGER)));
    en_play(1);
    for (int block = 0; block < 1600; ++block) {
        if (block % 200 == 0) en_fxs(EN_FXS_FL_DEPTH, (block / 200) % 2 ? 0 : 100);
        en_render(pcm, 256, 2048);
        for (int i = 0; i < 512; ++i) audible |= pcm[i] != 0;
        if (fwrite(pcm, sizeof pcm, 1, stdout) != 1) return 1;
    }
    assert(audible);
    return 0;
}
