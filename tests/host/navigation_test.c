/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include "../../web/emu/amb_web.c"
static void keypress(unsigned b,int ms) {
    web_buttons(1u<<b);run_ms(ms);web_buttons(0);run_ms(120);
}
static void rotate(int dir,int shifted) {
    if (shifted) {web_buttons(1u<<B_SEL);run_ms(60);}
    web_enc(EN_SELECT,dir);run_ms(90);
    if (shifted) {run_ms(840);web_buttons(0);run_ms(100);}
}
static void mixpress(int k) {
    web_buttons(1u<<B_GLO);run_ms(500);
    web_keys(1u<<k);run_ms(110);web_keys(0);run_ms(100);
    web_buttons(0);run_ms(100);
}
int main(void) {
    web_boot();run_ms(UI_SPLASH_MS+2000);
    int order[]={V_TEMPO,V_PAD,V_DRONE,V_CMEL,V_DRUMS,V_SPACE,V_MIXER,V_SETL,V_JAM};
    int mix=take_controls[TK_MIX],mode=take_controls[TK_MODE];
    assert(NAV_N==9 && ST_N==8);
    for(int g=0;g<NAV_N;g++){
        assert(ui.view==order[g] && !ui.brand);
        for(int i=1;i<nav[g].n;i++){
            rotate(1,1);
            assert(ui.view==nav[g].page[i]);
            assert(take_controls[TK_MIX]==mix && take_controls[TK_MODE]==mode);
        }
        rotate(1,0);
    }
    assert(ui.brand);
    for(int g=8;g>=0;g--){ rotate(-1,0);assert(ui.view==order[g]); }
    for(int i=0;i<4;i++){keypress(B_HOME,60);assert(ui.view==V_TEMPO);}
    web_buttons(1u<<B_GLO);run_ms(60);web_enc(EN_PRESET,1);run_ms(80);
    web_buttons(0);run_ms(100);assert(ui.view==V_TEMPO);
    keypress(B_ENV,620);assert(ui.view==V_PADENV);
    keypress(B_ENV,60);assert(ui.view==V_PAD);
    keypress(B_LFO,60);assert(ui.view==V_CMEL);
    keypress(B_LFO,650);assert(ui.view==V_SEEDS);
    keypress(B_LFO,70);assert(ui.view==V_DRONE);
    assert(view_knob(2)==P_BL_MODE && view_knob(3)==P_BL_LEN);
    keypress(B_LFO,650);assert(ui.view==V_DRBASS);
    keypress(B_SEQ,60);assert(ui.view==V_DRUMS);
    web_enc(EN_K2,1);run_ms(100);
    assert(proj.par[P_KIT_SNARE]==proj.par[P_KIT_KICK] && proj.par[P_KIT_PERC]==proj.par[P_KIT_HAT]);
    keypress(B_SEQ,650);assert(ui.view==V_SEQ);
    rotate(1,1);assert(ui.view==V_GROOVE);
    keypress(B_EDIT,700);assert(ui.view==V_PROG);
    keypress(B_FX,650);assert(ui.fx_menu && ui.fx_page);
    keypress(B_GLO,70);assert(!ui.fx_menu && ui.view==V_SETL);
    keypress(B_HOME,900);
    assert(ui.fx_page==18);
    web_enc(EN_K4,1);run_ms(120);assert(ui.count_bars==2);
    for(int i=1;i<=8;i++) {
        rotate(1,0);assert(ui.fx_page==ST_ORDER[i%8]);
        if(i==3){
            web_enc(EN_K1,1);run_ms(140);assert((glob.dj&7)==1);
            web_enc(EN_K3,1);run_ms(140);assert(sl_wait(ui.slsl));
            keypress(B_PLAY,60);assert(!ui.dj_on && !shuffle.active);
            keypress(B_PLAY,60);
        }
    }
    keypress(B_HOME,60);
    unsigned m[]={15,16,64,128};
    for(int j=0;j<4;j++) {
        mixpress(WHITE_KEY[j]);assert(ui.trk_m==m[j]);
        assert((en_trk_heard()&m[j])==m[j]);
        mixpress(WHITE_KEY[j+4]);assert(ui.trk_s==m[j]);
        mixpress(14);assert(!ui.trk_s && !ui.trk_m);
    }
    assert(!ui.dj_on && ui.view==V_TEMPO);
    assert(take_controls[TK_MODE]==mode && take_controls[TK_MIX]==mix);
    mixpress(24);assert(!ui.dj_on);
    puts("ROCK-1 main and detail navigation, holds, settings, DJ and Band Mix passed");
}
