/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdio.h>
#include <assert.h>
#include "../../web/emu/amb_web.c"

static void tap(int b)
{
    web_buttons(1u<<b); run_ms(70); web_buttons(0); run_ms(100);
}
static void snap(FILE *f)
{
    if (f) fwrite(web_fb(),1,115200,f);
}
int main(int argc, char **argv)
{
    FILE *f=argc>1 ? fopen(argv[1],"wb") : NULL;
    web_boot(); run_ms(UI_SPLASH_MS+1600);
    tap(B_ARP); tap(B_REC);
    assert(jr.armed && en_count_beat);
    while (!en_playing) run_ms(20);
    run_ms(450);
    assert(jr.recording && !jr.armed);
    web_keys(1); run_ms(500); snap(f); web_keys(0); run_ms(90);
    assert(jr_page[0].h.count==1 && jr_duration(jr_at(0))>60);
    int first=jr_at(0)->key;
    web_enc(EN_K1,1); run_ms(100);
    web_enc(EN_K2,1); run_ms(100);
    web_buttons(1u<<B_SEL); run_ms(40);
    web_keys(2); run_ms(150); web_keys(0); run_ms(50); web_buttons(0); run_ms(60);
    assert(jr_page[0].h.count==4 && (jr_at(1)->key&128));
    web_enc(EN_K1,1); run_ms(100);
    web_keys(8); run_ms(150); web_keys(0); run_ms(80);
    tap(B_REC); assert(!jr.recording && jr.dirty && jr_page[0].h.voices==7);
    tap(B_PLAY); run_ms(1400); snap(f);
    tap(B_HOME); run_ms(1400); snap(f);
    tap(B_SAVE); assert(!ui.song_menu && jr.linked==1 && !jr.dirty);
    run_ms(1400); snap(f);
    int p=proj.piece;
    boot(); run_ms(UI_SPLASH_MS+1200);
    assert(jr.ready && jr.linked==1 && proj.piece==p);
    transpose_key(1); ui.count_bars=0;
    tap(B_PLAY); run_ms(430);
    assert(jr.playing && jr.used==1 && jr.live[0].key==first+1 && en_cm_level>0);
    run_ms(2500); assert(!jr.used && jr.next==jr_page[0].h.count);
    tap(B_PLAY); assert(!jr.manual);
    web_enc(EN_PRESET,1); run_ms(300);
    assert(!jr.ready && proj.piece!=p);
    tap(B_PLAY); run_ms(750); tap(B_ARP); tap(B_REC);
    assert(jr.recording);
    for (int i=0;i<JR_MAX*10;i++) {
        jr_down(0,JAM_VOX,60+i%10,0);
        jr_release(0,en_jam_tick+2);
    }
    run_ms(50);
    assert(jr.dirty && !jr.recording && en_playing && jr_page[0].h.count==JR_MAX);
    tap(B_PLAY); run_ms(900);
    /* Legacy genre JAM with both spaces full. Promote in its own space,
       keeping the other recording and the complete second page. */
    assert(!active_song && jr_save(1));
    tap(B_SAVE);
    assert(active_song==2 && !jr.dirty && jr.linked==2 && jr.slot[0].personal==1);
    assert(!strcmp(ui.msg[0],"SAVED M02"));
    boot(); run_ms(UI_SPLASH_MS+1400);
    assert(jr.linked==2 && jr_page[0].h.count==JR_MAX && jr_at(JR_MAX-1)->key==69);
    assert(ui_restore_valid(OBJ_JAM_B,store[OBJ_JAM_B],store_len[OBJ_JAM_B]));
    assert(!ui_restore_valid(OBJ_JAM_B,store[OBJ_JAM_B],12));
    /* Physical torn writes are covered by the simulated NOR test. */
    assert(jr_at(734)->key==64 && jr_at(1468)->key==68);
    ui.song_index=0; load_song(0); run_ms(250);
    assert(jr.linked==1 && jr_at(0)->key==first);
    tap(B_ARP); web_buttons(1u<<B_REC); run_ms(770); web_buttons(0); run_ms(100);
    assert(ui.song_menu==LIB_MENU); tap(B_SAVE); assert(ui.song_menu==LIB_ASK); tap(B_SAVE);
    boot(); run_ms(UI_SPLASH_MS+1300);
    assert(!jr.slot[0].count && jr.slot[1].count==JR_MAX);
    if (proj.piece!=p) { web_enc(EN_PRESET,-1); run_ms(250); }
    assert(proj.piece==p && !jr.ready);
    /* Simulate both historical tail choices and migrate only on save. */
    for (unsigned tail=0;tail<2;tail++) {
        jr_header_t old={JR_LEGACY,42,1400,jr_source(),active_song,0,0,tail,1};
        for (int page=0;page<2;page++) {
            uint8_t data[3516];
            memcpy(data,&old,16);
            for (int i=0;i<700;i++) {
                int time=(page*700+i)*40;
                jr_note_t note={time,time>>8,255,63,64};
                memcpy(data+16+5*i,&note,5);
            }
            assert(!plat_store_save(30+(page?1+tail:0),data,sizeof data));
        }
        jr_scan(); jr_load();
        assert(jr.ready && jr.linked==1 && store[30][3]=='1');
        for(int i=0;i<1400;i++)assert(jr_time(i)==i*40 && jr_duration(jr_at(i))==16383);
        jr.dirty=1; assert(jr_save(0));
        jr_scan(); jr_load();
        assert(jr.ready && jr_time(1399)==55960 && store[30][3]=='2');
    }
    jr.dirty=0; jr_record(); jr.armed=0; jr.recording=1; en_playing=1; jr.prev=0;
    for(int i=0;i<JR_MAX;i++){
        en_jam_tick=i==JR_MAX-1?131071u:(unsigned)i*59u;
        jr_down(0,JAM_VOX,60,0); jr_release(0,en_jam_tick+10);
    }
    jr_finish(131072);
    assert(jr_save(0));
    jr_scan(); jr_load();
    assert(jr.ready && jr.slot[0].count==2200 && jr.slot[1].count==2200);
    for(int i=0;i<JR_MAX;i++)assert(jr_time(i)==(i==2199?131071:i*59));
    if (f) fclose(f);
    puts("Jam recording, playback, two slots, reboot, interrupted write and delete passed");
}
