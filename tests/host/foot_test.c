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
    ui_splash_ms = 0;
    boot();
    run_ms(2600);
    assert(en_playing);
    int mode = K_FXP + 4*FXP_MIDIIN;
    for (int i = 0; i <= 5; i++) {
        fxp_set(mode,i);
        settings_save();
        ui.min_pads = 99;
        settings_load();
        assert(ui.min_pads == i);
    }
    for (int i=0;i<EN_NBASS;++i) {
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
    assert(!en_playing);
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
    puts("Foot CC, channel, held switches, ending, settings and all bass slots passed");
}
