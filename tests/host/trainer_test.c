/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include "../../web/emu/amb_web.c"

static void press(int b,int n)
{
    web_buttons(1u<<b);run_ms(n);web_buttons(0);run_ms(120);
}
static void mark(int i)
{
    web_buttons(1u<<B_SEL);run_ms(50);
    web_keys(1u<<BLACK_KEY[i]);run_ms(60);web_keys(0);
    web_buttons(0);run_ms(60);
}
static void bar_at(unsigned n)
{
    for (int i=0;i<600 && (!en_bars || (en_bars-1)/16+1!=n);i++) run_ms(10);
    assert(en_playing && en_bars && (en_bars-1)/16+1==n);
}
int main(void)
{
    web_boot();run_ms(UI_SPLASH_MS+2100);
    press(B_HOME,850);
    web_enc(EN_SELECT,1);run_ms(100);
    assert(ui.fx_page==FXP_TRAIN+1);
    knob_set(view_knob(0),150);
    assert(ui.trainer[0]==120);
    knob_set(view_knob(1),128);
    knob_set(view_knob(2),5);
    knob_set(view_knob(3),2);
    run_ms(200);
    assert(ui.trainer[2]==5 && ui.trainer[3]==2);
    set_view(V_TEMPO);ui.fx_menu=ui.fx_page=0;
    ui.count_bars=0;
    press(B_PLAY,60);
    int original=proj.par[P_TEMPO];
    for (unsigned i=1;i<4;i++) bar_at(i);
    assert(en_part==PART_INTRO && en_part_bar==3);
    int root=en_chord_root;
    mark(0);assert(en_loop_a==3);
    bar_at(4);bar_at(5);
    assert(en_part==PART_VERSE);
    mark(1);assert(en_loop_b==5);
    for (int i=0;i<5;i++) {
        bar_at(3);
        assert(en_part==PART_INTRO && en_part_bar==3 && root==en_chord_root);
        assert(en_train_bpm==(i<2?120:i<4?125:128));
        bar_at(4);bar_at(5);assert(en_part==PART_VERSE && en_part_bar==1);
    }
    mark(2);assert(!en_train_bpm && !en_loop_a && !en_loop_b && proj.par[P_TEMPO]==original);
    bar_at(6);mark(0);mark(1);assert(en_loop_a==6 && en_loop_b==6);
    run_ms(2500);assert(en_part_bar==2 && en_train_bpm==120);
    press(B_PLAY,50);
    assert(!en_playing && !en_loop_a && !en_train_bpm);
    puts("Trainer: knobs, inclusive cross-section loop, single bar, ramp, cap, clear and stop OK");
}
