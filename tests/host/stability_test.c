/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdio.h>
#include <assert.h>
#include "../../web/emu/amb_web.c"

static void tap(int b)
{
    web_buttons(1u<<b); run_ms(70); web_buttons(0); run_ms(100);
}
static void check_load(void)
{
    int32_t out[512];
    /* Cross both clock and late counter wrap. Drain commands as the ISR does. */
    const uint32_t start = UINT32_MAX - 5000u;
    #define STEP(ms, xr, lt, cpu, playing, expected) do { \
        load_tick(start + (ms), xr, UINT32_MAX - 4u + (lt), cpu, playing, 1); \
        en_render(out, 256, 2800); \
        assert(en_shed_level == (expected)); \
    } while (0)
    en_shed(0);
    STEP(0,0,0,0,0,0);
    STEP(1,0,0,70,1,1);
    STEP(9999,0,5,70,1,1);
    STEP(10001,0,6,70,1,2);
    STEP(11000,0,6,92,1,2);
    STEP(12000,0,9,92,1,2);
    STEP(20001,0,9,92,1,3);
    STEP(20002,0,9,60,1,3);
    STEP(40000,0,9,60,1,3);
    STEP(40001,0,9,60,1,2);
    STEP(60001,0,9,60,1,1);
    STEP(80001,0,9,60,1,1);
    STEP(80002,1,9,60,1,2);
    STEP(80003,2,9,60,1,2);
    STEP(84002,3,9,60,1,3);
    STEP(85000,3,9,0,0,3);
    #undef STEP
    en_shed(0);
    load_tick(plat_ms(),0,0,0,0,0);
    en_render(out,256,2800);
    puts("load windows, pressure, dropout cooldown, recovery and counter wrap passed");
}

int main(void) {
 web_boot(); run_ms(UI_SPLASH_MS+1600);
 check_load();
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

 /* Retain object 3 as opaque data across a reboot. */
 uint8_t bank[2056] = {'V','O','X','1',16}, copy[sizeof bank];
 for (unsigned i=8; i<sizeof bank; ++i) bank[i]=(uint8_t)(i & 127);
 assert(OBJ_VOICES==3 && EN_NCMSND==58);
 assert(ui_restore_valid(3,bank,sizeof bank));
 assert(!ui_restore_valid(3,bank,sizeof bank-1));
 bank[4]=17;
 assert(!ui_restore_valid(3,bank,sizeof bank));
 bank[4]=16;
 assert(plat_store_restore(3,bank,sizeof bank)==0);
 web_boot();
 run_ms(UI_SPLASH_MS+1600);
 assert(plat_store_load(3,copy,sizeof copy)==sizeof copy);
 assert(!memcmp(copy,bank,sizeof bank));
 puts("legacy bank backup preserved");
}
