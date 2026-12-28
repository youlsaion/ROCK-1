/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include "../../web/emu/amb_web.c"
static void press(int n) {
    web_foot_cc(0,n,127);run_ms(50);
    web_foot_cc(0,n,0);run_ms(50);
}
int main(void) {
    web_boot(); run_ms(UI_SPLASH_MS+3000);
    web_buttons(1u<<B_HOME);run_ms(850);web_buttons(0);run_ms(100);
    web_enc(EN_SELECT,1);run_ms(80);web_enc(EN_SELECT,1);run_ms(80);
    assert(ui.fx_page==FXP_GUITAR+1);
    for(int j=0;j<4;j++){
        web_enc(EN_K1+j,1);run_ms(120);assert(ui.guitar[j]==1);
        web_enc(EN_K1+j,-1);run_ms(120);assert(ui.guitar[j]==0);
    }
    web_buttons(1u<<B_HOME);run_ms(70);web_buttons(0);run_ms(120);
    ui.min_pads=5; ui.min_ch=1;
    press(112); assert(ui.guitar[1]==1);
    for(int i=0;i<500;i++){
        press(113); assert(ui.guitar[0]==(i+1)%5);
        int pair[6][2],lo=guitar_window(pair);
        for(int j=0;j<6;j++)assert(lo>=0 && pair[j][0]>=lo && pair[j][1]<=lo+4 && pair[j][1]>pair[j][0]);
    }
    press(114); assert(ui.guitar[0]==4);
    press(115); assert(en_trio);
    press(102);
    run_ms(3600);assert(en_playing);
    int part=en_part;
    press(118);assert(en_hold);run_ms(22000);assert(en_part==part);
    press(118);assert(!en_hold);
    press(117);assert(en_loop_a);run_ms(2400);
    press(117);assert(en_loop_b);
    press(119);assert(ui.trainer[2]);press(119);assert(!ui.trainer[2]);
    press(117);assert(!en_loop_a);
    press(116);run_ms(2600);assert(en_live==LIVE_TRADE);
    press(116);run_ms(2600);assert(en_live!=LIVE_TRADE);
    fxp_set(K_FXP+4*FXP_GUITAR+3,1);
    press(116);run_ms(2700);assert(en_live==LIVE_TRADE && en_live_left>8);
    press(116);press(115); assert(!en_trio);
    puts("Guitar CC, 500 pattern changes, hold, A-B, trainer and trade OK");
}
