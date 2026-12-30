/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdio.h>
#include <assert.h>
#include "../../web/emu/amb_web.c"
static void tap_jam(int b)
{
    web_buttons(1u<<b); run_ms(70);
    web_buttons(0); run_ms(90);
}
static void turn_jam(int k,int d) {web_enc(k,d);run_ms(90);}
static int vocal_output(void)
{
    static int32_t samples[512];
    static int16_t stems[256*EN_NST];
    en_usb_stems = stems;
    en_render(samples,256,2048);
    en_usb_stems = NULL;
    for (int i=0; i<256; i++)
        if (stems[i*EN_NST+EN_ST_PLUCK]) return 1;
    return 0;
}

int main(void)
{
    web_boot();run_ms(UI_SPLASH_MS+1900);
    set_view(V_LINKS);
    tap_jam(B_HOME);tap_jam(B_SEQ);assert(ui.view==V_DRUMS);
    tap_jam(B_SEQ);assert(ui.view==V_DRUMS);
    web_buttons(1u<<B_SEQ);run_ms(850);web_buttons(0);run_ms(90);
    assert(ui.view==V_SEQ);tap_jam(B_SEQ);assert(ui.view==V_DRUMS);
    set_view(V_TEMPO);tap_jam(B_LFO);assert(ui.view==V_CMEL);
    int vox=take_controls[TK_TONE], bass=proj.par[P_DR_INST];
    assert(view_knob(1)==K_TAKE+TK_TONE);
    tap_jam(B_LFO);assert(ui.view==V_DRONE && view_knob(1)==P_DR_INST);
    tap_jam(B_LFO);assert(ui.view==V_CMEL);
    assert(take_controls[TK_TONE]==vox && proj.par[P_DR_INST]==bass);
    web_buttons(1u<<B_SEL);run_ms(60);turn_jam(EN_SELECT,1);web_buttons(0);run_ms(90);assert(ui.view==V_SEEDS);
    tap_jam(B_LFO);assert(ui.view==V_DRONE);
    tap_jam(B_ENV);assert(ui.view==V_PAD);
    assert(view_knob(2)==P_PADTONE);
    tap_jam(B_ARP);assert(ui.view==V_JAM && ui.jam_voice==JAM_VOX);
    int mode=take_controls[TK_MODE];
    web_keys(1);run_ms(160);
    assert(en_cm_level>.01f && !en_playing && vocal_output());
    int first=en_cm_note;
    web_keys(1|1u<<7);run_ms(100);assert(en_cm_note>first);
    web_keys(1);run_ms(100);assert(en_cm_note==first);
    web_keys(0);run_ms(620);assert(en_cm_level<.001f && !vocal_output());
    turn_jam(EN_K2,1);assert(ui.jam_mode==2);
    turn_jam(EN_K2,-1);assert(!ui.jam_mode);
    turn_jam(EN_K1,1);assert(ui.jam_voice==JAM_KEYS);
    turn_jam(EN_K1,1);assert(ui.jam_voice==JAM_BASS);
    turn_jam(EN_K1,-1);turn_jam(EN_K1,-1);
    assert(ui.jam_voice==JAM_VOX);
    en_play(1);run_ms(12000);
    int count=en_cm_count;run_ms(5000);assert(en_cm_count==count);
    web_keys(1);run_ms(100);assert(en_cm_level>.01f && vocal_output());
    tap_jam(B_LFO);web_keys(0);run_ms(6000);
    assert(ui.view==V_CMEL && take_controls[TK_MODE]==mode && en_cm_count>count+1);
    en_play(0);run_ms(200);knob_set(K_TAKE+TK_MODE,0);
    tap_jam(B_ARP);web_keys(1);run_ms(110);assert(en_cm_level>.01f && vocal_output());
    tap_jam(B_HOME);web_keys(0);run_ms(200);
    assert(take_controls[TK_MODE]==0 && en_cm_level<.001f);
    puts("JAM VOX, note release, automatic handoff, OFF, SEQ and LFO passed");
}
