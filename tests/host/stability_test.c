/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdio.h>
#include <assert.h>
#include "../../web/emu/amb_web.c"

static void tap(int b)
{
    web_buttons(1u<<b); run_ms(70); web_buttons(0); run_ms(100);
}
int main(void) {
 web_boot(); run_ms(UI_SPLASH_MS+1600);
 assert(!ui_pressure(0,0,0));
 assert(!ui_pressure(999,88,1));
 assert(ui_pressure(1000,88,1));
 assert(ui_pressure(2000,83,1));
 assert(ui_pressure(4999,82,1));
 assert(!ui_pressure(5000,82,1));
 assert(!ui_pressure(plat_ms(),0,0));
 web_buttons(1u<<B_HOME);run_ms(850);web_buttons(0);run_ms(100);
 web_enc(EN_SELECT,-1);run_ms(1500);
 assert(ui.fx_page==FXP_HEALTH+1);
 tap(B_HOME);run_ms(500);
 tap(B_ARP);tap(B_REC);
 for(int i=0;i<500&&!en_playing;i++) run_ms(20);
 assert(en_playing && jr.recording);
 knob_set(P_REVERB,100);knob_set(P_SIZE,100);knob_set(P_RV_X,100);knob_set(P_RV_DAMP,0);knob_set(P_RV_PRE,100);
 for(int i=0;i<3600;i++){
  if(!(i%100))knob_set(P_RV_TYPE,(i/100)%4);
  web_keys(1u<<(i%20));run_ms(35);web_keys(0);run_ms(25);
  assert(jr_page[0].h.count<=JR_MAX);
  if(i==1399||i==3599)printf("events=%d saved_notes=%d playing=%d recording=%d dirty=%d reverb=%d size=%d\n",i+1,jr_page[0].h.count,en_playing,jr.recording,jr.dirty,proj.par[P_REVERB],proj.par[P_SIZE]);
 }
 assert(jr.dirty && !jr.recording && en_playing && jr_page[0].h.count==JR_MAX);
 tap(B_PLAY);run_ms(500);tap(B_SAVE);run_ms(500);
 assert(active_song==1 && !jr.dirty);
 boot();run_ms(UI_SPLASH_MS+1400);
 assert(jr_page[0].h.count==JR_MAX && jr.linked);
 tap(B_PLAY);run_ms(4500);
 int changes=0;
 for(int i=0;i<60;i++){
  int before=proj.piece;
  web_enc(EN_PRESET,1);run_ms(200);
  changes+=before!=proj.piece;
 }
 /* FULL restarts the count-in on each selection. */
 assert(changes==60 && (en_count_beat || en_playing));
 run_ms(6000);
 assert(en_playing);
 printf("%d piece changes during playback passed\n",changes);
 puts("max reverb / 3600 keys / 216 seconds / save and reboot passed");
}
