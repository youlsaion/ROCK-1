/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include "../../web/emu/amb_web.c"

static void verify(void)
{
    unsigned root = en_playing ? en_chord_root % 12 : sound_root();
    uint32_t tones = en_playing ? en_live_tones() : pool_abs();
    assert(scale_lit && !(lit_keys & dim_keys));
    for (int i=0; i<NKEYS; ++i) {
        unsigned pc=jam_key_pc(i);
        int level = (lit_keys >> i & 1) ? 100 : (dim_keys >> i & 1) ? 20 : 0;
        assert(level == ((ui.keys >> i & 1) || pc==root ? 100 :
                         (tones >> pc & 1) ? 20 :
                         ((pool_abs() & ~solo_cautions(tones)) >> pc & 1) ? 20 : 0));
    }
}

int main(void)
{
    /* A major over E Dorian: D is a caution unless explicitly voiced. */
    unsigned a=(1u<<9)|(1u<<1)|(1u<<4);
    assert(chord_cautions(9,a) & (1u<<2));
    assert(!(chord_cautions(9,a|4u) & 4u));
    web_boot(); run_ms(UI_SPLASH_MS+1900);
    web_buttons(1u<<B_ARP); run_ms(70); web_buttons(0); run_ms(1300);
    assert(ui.view==V_JAM && !ui.jam_mode);
    verify();
    assert(dim_keys && (lit_keys & (1u<<WHITE_KEY[4])));
    unsigned black=1u<<BLACK_KEY[0];
    assert(!((lit_keys|dim_keys) & black));
    web_keys(black); run_ms(90); assert(lit_keys & black); verify();
    web_keys(0); run_ms(100); verify();
    ui.count_bars=0;
    web_buttons(1u<<B_PLAY); run_ms(70); web_buttons(0); run_ms(450);
    assert(en_playing && lit_keys && scale_lit && dim_keys);
    verify();
    unsigned first=en_chord_root;
    for(int i=0;i<100 && first==en_chord_root;i++) run_ms(100);
    run_ms(150);
    assert(first!=en_chord_root);
    verify();
    ui.jam_mode=1; run_ms(120); assert(!scale_lit);
    puts("JAM LED levels, held keys, chord change and mode exit OK");
    return 0;
}
