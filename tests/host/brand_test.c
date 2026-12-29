/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include "../../web/emu/amb_web.c"

static void push(unsigned mask,int ms) {
    web_buttons(mask);run_ms(ms);web_buttons(0);run_ms(160);
}
int main(void) {
    web_boot();run_ms(UI_SPLASH_MS+2400);
    push(1u<<B_ARP,60);assert(ui.view==V_JAM);
    web_enc(EN_SELECT,1);run_ms(250);
    assert(ui.brand && ui.view!=V_JAM);
    unsigned blits=web_blits();
    web_enc(EN_SELECT,1);run_ms(600);
    assert(ui.brand && web_blits()==blits);
    web_enc(EN_SELECT,-1);run_ms(180);
    assert(!ui.brand && ui.view==V_JAM);
    web_enc(EN_SELECT,1);run_ms(180);
    push(1u<<B_PLAY,60);run_ms(3600);assert(ui.brand && en_playing);
    push(1u<<B_PLAY,60);assert(!en_playing);
    push((1u<<B_SEL)|(1u<<B_PLAY),90);run_ms(3600);
    assert(ui.brand && shuffle.active && en_playing);
    push(1u<<B_OCTUP,750);run_ms(3600);
    assert(ui.brand && shuffle.active && shuffle.pos==1 && en_playing);
    ui.saver=1;ui.act_t=ui.turn_t=plat_ms()-300000u;saver_tick();
    assert(!ui.saver_on);
    push(1u<<B_HOME,70);
    assert(!ui.brand && ui.view==V_TEMPO && shuffle.active && en_playing);
    puts("Logo, idle blits, navigation, transport, Smart DJ, skip and saver OK");
}
