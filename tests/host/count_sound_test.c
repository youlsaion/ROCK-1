/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include "../../web/emu/amb_web.c"

static double energy(int frames)
{
    int32_t out[512];
    double sum = 0;
    while (frames) {
        int n = frames > 256 ? 256 : frames;
        en_render(out, n, 3072);
        for (int i = 0; i < 2*n; i++) sum += (double)out[i] * out[i];
        frames -= n;
    }
    return sum;
}

int main(void)
{
    web_boot();
    run_ms(UI_SPLASH_MS + 1900);
    assert(!ui.count_click);
    web_buttons(1u << B_HOME);
    run_ms(850);
    web_buttons(0);
    run_ms(70);
    assert(ui.fx_page == 18);
    web_enc(EN_K3, 1);
    run_ms(70);
    assert(ui.count_click && ui.set_dirty);
    settings_save();
    web_enc(EN_K3, -1);
    run_ms(70);
    assert(!ui.count_click);
    settings_load();
    assert(ui.count_click);
    en_set(P_TEMPO, 120);
    for (int click = 1; click >= 0; click--) {
        if (!click) {
            web_enc(EN_K3, -1);
            run_ms(70);
            assert(!ui.count_click);
        }
        en_play_count(2);
        for (int beat = 1; beat <= 8; beat++) {
            double start = energy(1024);
            energy(5120);
            double tail = energy(1024);
            energy(22050 - 7168);
            assert(!en_playing && en_count_beat == beat && start > 0);
            assert((tail > start * 0.01) == (!click && beat % 4 == 0));
        }
        energy(1);
        assert(en_playing);
        en_play(0);
        energy(256);
    }
    puts("Settings K3, persistence, click and closed/closed/closed/open passed");
}
