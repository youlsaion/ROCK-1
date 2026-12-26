/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include "../../web/emu/amb_web.c"

static void hit(int b, int ms)
{
    web_buttons(1u<<b); run_ms(ms);
    web_buttons(0); run_ms(90);
}
static void library(int action)
{
    set_view(V_GLOBAL);
    hit(B_SAVE,750);
    assert(ui.song_menu==LIB_MENU);
    web_enc(EN_SELECT,action); run_ms(100); hit(B_SAVE,60);
    assert(ui.song_menu);
}
static void shot(FILE *f)
{
    run_ms(1700);
    if (f) fwrite(web_fb(),1,115200,f);
}
int main(void)
{
    FILE *f=fopen("/work/screens.bin","wb");
    web_boot(); run_ms(UI_SPLASH_MS+2000);
    int g=proj.genre, p=proj.piece, tempo=proj.par[P_TEMPO];
    knob_set(P_TEMPO,tempo+2);
    assert(current_dirty());
    shot(f);
    set_view(V_GLOBAL); shot(f);
    library(ACT_COPY); shot(f);
    hit(B_SAVE,60);
    assert(active_song==1 && current_saved() && !current_dirty() && !project_saved(p));
    shot(f);
    knob_set(P_TEMPO,tempo+4);
    library(ACT_RELOAD); shot(f);
    assert(ui.song_menu && current_dirty());
    hit(B_SAVE,60);
    assert(!current_dirty() && proj.par[P_TEMPO]==tempo+2);
    project_piece(p);
    assert(!active_song && proj.par[P_TEMPO]==tempo);
    genre_step(1);
    library(ACT_LOAD);
    assert(!ui.song_index);
    hit(B_PLAY,60);
    assert(!en_playing && active_song==1 && proj.genre==g && proj.par[P_TEMPO]==tempo+2);
    knob_set(P_TEMPO,tempo+6);
    set_view(V_GLOBAL); hit(B_SAVE,60);
    assert(!current_dirty());
    remember_played(); project_flush(); project_start(0);
    assert(active_song==1 && proj.par[P_TEMPO]==tempo+6);
    project_piece(p);
    knob_set(P_TEMPO,tempo+1); project_piece_save(); project_flush(); /* legacy bank */
    assert(project_saved(p));
    knob_set(P_TEMPO,tempo+5);
    library(ACT_RELOAD); hit(B_SAVE,60);
    assert(!active_song && !current_dirty() && proj.par[P_TEMPO]==tempo+1);
    for (int j=1; j<SONG_COUNT; j++) {
        knob_set(P_TEMPO,100+j);
        library(ACT_COPY);
        assert(ui.song_index==j);
        hit(B_SAVE,60);
        assert(active_song==j+1 && !current_dirty());
    }
    knob_set(P_TEMPO,122);
    library(ACT_COPY);
    hit(B_SAVE,60);
    assert(ui.song_confirm==2);
    hit(B_HOME,60);
    assert(current_dirty() && active_song==18);
    assert(song_decode(17) && song_slot.par[P_TEMPO]==117);
    library(ACT_COPY); hit(B_SAVE,60); hit(B_SAVE,60);
    assert(!current_dirty() && active_song==18);
    remember_played(); project_flush(); project_start(0);
    for (int j=0; j<SONG_COUNT; j++) {
        assert(song_decode(j));
        assert(song_slot.par[P_TEMPO]==(j==0 ? tempo+6 : j==17 ? 122 : 100+j));
    }
    assert(ui_restore_valid(OBJ_SONG_B,store[OBJ_SONG_B],store_len[OBJ_SONG_B]));
    assert(!ui_restore_valid(OBJ_SONG_A,store[OBJ_SONG_B],store_len[OBJ_SONG_B]));
    assert(!ui_restore_valid(OBJ_SONG_B,store[OBJ_SONG_B],store_len[OBJ_SONG_B]-1));
    piece_factory();
    assert(project_saved(p) && active_song==18);
    project_piece(p);
    assert(proj.par[P_TEMPO]==tempo+1);
    project_piece_factory(); project_flush();
    knob_set(P_TEMPO,tempo+3);
    library(ACT_RELOAD); hit(B_SAVE,60);
    assert(!current_saved() && !current_dirty() && proj.par[P_TEMPO]==tempo);
    hit(B_SAVE,60);
    assert(!active_song && !strcmp(ui.msg[0],"MY SONGS FULL"));
    assert(song_decode(0) && song_slot.par[P_TEMPO]==tempo+6);
    library(ACT_LOAD); hit(B_PLAY,60);
    assert(active_song==1);
    /* A tap saves without navigation or queued section changes, even with FX open. */
    for (int v=0; v<=NVIEWS; v++) {
        int page = v==NVIEWS ? V_TEMPO : v;
        set_view(page);
        ui.fx_menu = v==NVIEWS;
        knob_set(P_TEMPO,proj.par[P_TEMPO]==110 ? 111 : 110);
        assert(current_dirty());
        int req = en_sec_req;
        hit(B_SAVE,60);
        assert(active_song==1 && !current_dirty() && ui.view==page && !ui.song_menu);
        assert(en_sec_req==req && ui.fx_menu==(v==NVIEWS));
        hit(B_SAVE,750);
        assert(ui.song_menu && !ui.fx_menu && en_sec_req==req);
        hit(B_HOME,60);
    }
    en_play(1); run_ms(100);
    knob_set(P_TEMPO,105);
    int req = en_sec_req;
    hit(B_SAVE,60);
    assert(en_playing && !current_dirty() && en_sec_req==req);
    knob_set(P_TEMPO,107);
    hit(B_SAVE,750);
    assert(en_playing && current_dirty() && !ui.song_menu && en_sec_req==req);
    puts("SAVE tap and hold across pages, FX and playback passed");
    if (f) fclose(f);
    puts("My Songs storage and controls passed");
}
