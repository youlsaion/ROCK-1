/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdio.h>
#include <assert.h>
#include "../../web/emu/amb_web.c"
static FILE *out;
static void shot(void) {
    run_ms(100);
    if (out) fwrite(web_fb(),1,115200,out);
}
static void hit(int b) {
    web_buttons(1u<<b); run_ms(80); web_buttons(0); run_ms(100);
}
static void menu(int action) {
    web_buttons(1u<<B_SAVE); run_ms(700); web_buttons(0); run_ms(100);
    assert(ui.song_menu==LIB_MENU);
    web_enc(EN_SELECT,action); run_ms(100); shot();
    hit(B_SAVE);
}
static void record(void) {
    ui.count_bars=0;
    hit(B_ARP); hit(B_REC); run_ms(250);
    web_keys(1); run_ms(350); web_keys(0); run_ms(100);
    assert(jr.recording);
    hit(B_SAVE); run_ms(500);
    assert(en_playing && !jr.recording && !jr.dirty && here());
    hit(B_PLAY); hit(B_HOME); run_ms(1500);
}
int main(int argc,char **argv) {
    if (argc>1) out=fopen(argv[1],"wb");
    web_boot(); run_ms(UI_SPLASH_MS+1600);
    host_seamless=argc>2;
    /* The name sync command must not enter restore mode or disturb transport. */
    uint8_t bank[sizeof names];
    memcpy(bank,&names,sizeof names);
    int pos=4+jr_source()*(NAME_LEN+1);
    memcpy(bank+pos,"Live Mix",9);
    uint32_t rev=ui_title_revision();
    assert(ui_sync_names(bank,sizeof bank-1,rev)==2);
    ui.count_bars=0; hit(B_PLAY); run_ms(400);
    uint32_t tick=en_jam_tick;
    if (!host_seamless) {
        assert(ui_sync_names(bank,sizeof bank,rev)==4);
        assert(!names.title[jr_source()][0]);
        hit(B_PLAY);
    }
    assert(!ui_sync_names(bank,sizeof bank,rev));
    assert(!strcmp(song_title(jr_source(),0),"Live Mix"));
    assert(!strcmp(ui.msg[0],"NAME UPDATED"));
    assert(!plat_store_locked() && !ui_restore_state());
    assert(ui_sync_names(bank,sizeof bank,rev)==5);
    memcpy(bank+pos,"Live Two",9);
    assert(!ui_sync_names(bank,sizeof bank,ui_title_revision()));
    run_ms(300);
    if (host_seamless) {
        assert(en_playing && en_jam_tick>tick);
        hit(B_PLAY);
    }
    boot(); run_ms(UI_SPLASH_MS+1500);
    assert(!strcmp(song_title(jr_source(),0),"Live Two"));
    puts("Continuous name sync, safe busy response, stale edits, persistence and transport passed");
    record();
    assert(active_song==1 && jr.linked==1 && !project_saved(proj.piece));
    int src=jr_source(),key=jr_at(0)->key;
    menu(ACT_COPY); shot(); hit(B_SAVE);
    assert(active_song==2 && here() && !jr.dirty && jr.linked==2);
    assert(take_slot(src,1)==0 && take_slot(src,2)==1 && jr_at(0)->key==key);
    menu(ACT_NAME);
    web_enc(EN_K1,1); run_ms(100); shot();
    char ch=manager.draft[0]; hit(B_SAVE);
    assert(names.title[SONG_BASE+1][0]==ch);
    boot(); run_ms(UI_SPLASH_MS+1300);
    assert(active_song==2 && here() && song_title(src,2)[0]==ch);
    assert(ui_restore_valid(OBJ_NAMES,store[OBJ_NAMES],store_len[OBJ_NAMES]));
    menu(ACT_LOAD); shot(); hit(B_HOME);
    menu(ACT_COPY); hit(B_SAVE); shot();
    assert(ui.song_menu==LIB_FULL && manager.replace==0);
    hit(B_SAVE); hit(B_HOME);
    assert(active_song==2 && !song_source[2] && take_slot(src,1)==0);
    menu(ACT_COPY); hit(B_SAVE); hit(B_SAVE); hit(B_SAVE);
    assert(active_song==3 && here() && take_slot(src,1)<0 && take_slot(src,2)==1);
    menu(ACT_DELETE); shot(); hit(B_SAVE);
    assert(!here() && take_slot(src,3)<0 && ui_restore_valid(OBJ_JAM_A,store[OBJ_JAM_A],store_len[OBJ_JAM_A]));
    menu(ACT_LOAD); web_enc(EN_SELECT,-1); run_ms(100); hit(B_PLAY);
    assert(active_song==2 && here() && jr_at(0)->key==key);
    menu(ACT_COPY); web_enc(EN_SELECT,-1); run_ms(100); hit(B_SAVE); hit(B_SAVE);
    assert(active_song==3 && here());
    web_enc(EN_PRESET,1); run_ms(400);
    assert(!active_song && !here());
    knob_set(P_TEMPO,133);
    hit(B_ARP); ui.count_bars=0; hit(B_REC);
    web_keys(1); run_ms(150); web_keys(0); run_ms(100); hit(B_PLAY);
    hit(B_HOME); hit(B_SAVE); shot();
    assert(ui.song_menu==LIB_FULL && jr.dirty && current_dirty());
    web_enc(EN_SELECT,1); run_ms(100); hit(B_SAVE); shot(); hit(B_SAVE);
    assert(!jr.dirty && !current_dirty() && here() && jr.linked==2);
    boot(); run_ms(UI_SPLASH_MS+1500);
    assert(here() && proj.par[P_TEMPO]==133);
    assert(active_song==4); menu(ACT_FACTORY); assert(!ui.song_menu);
    assert(!project_saved(proj.piece) && here());
    if (out) fclose(out);
    puts("Unified live save, copy, rename, cancellation, replacement, delete and factory reset passed");
}
