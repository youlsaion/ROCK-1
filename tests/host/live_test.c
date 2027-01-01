/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include "../../web/emu/amb_web.c"
static void stop(void) { shuffle_off(); en_play(0); run_ms(350); }
static void save(void) {
    web_buttons(1u<<B_SAVE); run_ms(100); web_buttons(0); run_ms(1500);
}
int main(void) {
    web_boot(); run_ms(UI_SPLASH_MS+1600);
    int src=sl_id()-1, bpm=proj.par[P_TEMPO];
    knob_set(P_TEMPO,bpm+2); save(); assert(active_song==1);
    assert(live_load(src));run_ms(200);
    knob_set(P_TEMPO,bpm+7); save(); assert(active_song==2);
    assert(song_source[0]==song_source[1]);
    assert(live_load(220));assert(proj.par[P_TEMPO]==bpm+2);run_ms(900);
    uint8_t buf[63]={7};
    buf[21]=222;buf[22]=221;buf[24]=1;buf[37]=1;buf[38]=2;buf[40]=12;
    memcpy(buf+41,song_source,18);
    uint32_t sum=compose_check(buf,59);memcpy(buf+59,&sum,4);
    assert(!ui_create_song(buf,sizeof buf,title_revision));
    assert(ui_create_song(buf,sizeof buf,title_revision)==5);
    assert(sl_find()==1);
    set_view(V_SETL);run_ms(500);
    web_buttons(1u<<B_SEL);run_ms(100);web_enc(EN_K1,-1);run_ms(100);
    web_buttons(0);run_ms(600);assert(glob.dj==11);
    web_buttons(1u<<B_SEL);run_ms(100);
    web_enc(EN_K2,1);run_ms(100);assert(glob.dj==19);
    web_enc(EN_K1,1);run_ms(100);assert(glob.dj==20);
    web_enc(EN_K2,1);run_ms(100);assert(glob.dj==4);
    web_enc(EN_K2,-1);run_ms(100);assert(glob.dj==20);
    web_buttons(0);run_ms(600);
    glob.dj=12;shuffle_start();run_ms(300);
    assert(shuffle.active && active_song==2 && proj.par[P_TEMPO]==bpm+7 && !shuffle.patched);
    en_shuffle_end++;run_ms(300);
    assert(shuffle.waiting && !en_playing && !en_count_beat && active_song==1 && proj.par[P_TEMPO]==bpm+2);
    foot_cc(102,127);run_ms(300);assert(!shuffle.waiting && (en_playing||en_count_beat));
    foot_cc(111,127);run_ms(300);assert(!active_song && sl_id()==1);
    foot_cc(110,127);run_ms(300);assert(active_song==1 && shuffle.waiting);
    stop();
    glob.dj=3;shuffle_start();run_ms(300);assert(shuffle.count==2 && shuffle.active);
    shuffle_skip(1);run_ms(500);assert(active_song==2);stop();
    glob.dj=2;shuffle_start();assert(!shuffle.active);
    favorite_toggle();shuffle_start();run_ms(300);assert(shuffle.count==1 && shuffle.active);stop();
    glob.dj=1;shuffle_start();run_ms(300);assert(shuffle.count==10);
    for(int j=0;j<10;j++)assert(shuffle.order[j]/10==src/10);
    stop();glob.dj=12;project_globals();assert(!project_flush_globals());
    web_boot();run_ms(UI_SPLASH_MS+1800);
    assert(glob.dj==12 && glob.sl[1]==221 && sl_wait(1));
    /* A missing personal bank must never redirect an old cue to a new copy. */
    web_store_set_len(OBJ_SONG_A,0);
    web_boot();run_ms(UI_SPLASH_MS+1600);
    assert(!glob.sl[0] && !glob.sl[1] && !sl_wait(1) && glob.sl[3]==1);
    glob.dj=0;ui.count_bars=0;shuffle_start();run_ms(1000);
    for(int i=0;i<11;i++){shuffle_skip(1);run_ms(950);}
    assert(recent_count==10);
    uint16_t seeds[4];
    for(int i=0;i<4;i++) seeds[i]=en_take_id[i];
    int bass=proj.par[P_DR_INST], singer=take_controls[TK_TONE];
    stop();run_ms(500);
    int dest=free_song();assert(dest>=0);
    recent_save(recent_at(0));run_ms(900);
    assert(song_source[dest] && live_load(SONG_BASE+dest));run_ms(500);
    en_play_count(0);run_ms(500);
    for(int i=0;i<4;i++) assert(seeds[i]==en_take_id[i]);
    assert(singer==take_controls[TK_TONE] && bass==proj.par[P_DR_INST]);stop();
    puts("Mixed setlist, repeated source, DJ scopes, MIDI, wait, USB guard and reboot passed");
}
