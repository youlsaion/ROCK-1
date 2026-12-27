/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdio.h>
#include <assert.h>
#include "../../web/emu/amb_web.c"

static void press_for(int b, int ms)
{
    web_buttons(1u<<b);run_ms(ms);
    web_buttons(0);run_ms(100);
}
static void start_shuffle(void)
{
    web_buttons(1u<<B_SEL);run_ms(60);
    web_buttons((1u<<B_SEL)|(1u<<B_PLAY));run_ms(80);
    web_buttons(0);run_ms(160);
}
/* Observe each click boundary and the first downbeat on the 256-frame
 * host audio callback. At 44.1 kHz a block lasts just under 6 ms. */
static void check_count(int bars)
{
    int bpm=proj.par[P_TEMPO], clicks=4*bars;
    assert(en_count_beat==1 && !en_playing);
    int elapsed=0, last=1;
    int from=0;
    while (!en_playing && elapsed<16000) {
        run_ms(1); elapsed++;
        if (en_playing || en_count_beat!=last) {
            if (en_playing) assert(last==clicks);
            else assert(en_count_beat==last+1);
            if (last>1) {
                int err=(elapsed-from)*bpm-60000;
                assert(err>=-7*bpm && err<=7*bpm);
            }
            from=elapsed;
            last++;
        }
    }
    assert(en_playing && !en_count_beat && last==clicks+1);
    printf("Count-in %d BPM, %d beats, downbeat at %d ms after observation began\n",bpm,clicks,elapsed);
}
int main(void)
{
    web_boot();run_ms(UI_SPLASH_MS+1800);
    int first=proj.genre*NPIECES+proj.piece;
    int singer=take_controls[TK_TONE], tone=proj.par[P_PADTONE], oct=proj.par[P_OCT];
    assert(singer==VOX_MALE || singer==VOX_FEMALE);
    press_for(B_OCTUP,800);
    assert(!en_playing && proj.genre*NPIECES+proj.piece==first+1);
    press_for(B_OCTDN,800);
    assert(!en_playing && proj.genre*NPIECES+proj.piece==first && proj.par[P_OCT]==oct);
    start_shuffle();
    assert(shuffle.active && en_count_beat && en_song_pick==SONG_FULL);
    assert(shuffle.sound==0 && shuffle.patched);
    int seen[SONG_BASE]={0};
    for (int i=0;i<SONG_BASE;i++) assert(!seen[shuffle.order[i]]++);
    int keys=proj.par[P_PADTONE], bass=proj.par[P_DR_INST], kit=proj.par[P_KIT_KICK], vox=take_controls[TK_TONE];
    assert(vox==VOX_MALE || vox==VOX_FEMALE);
    press_for(B_OCTUP,1400);
    assert(shuffle.active && shuffle.pos==1 && en_count_beat);
    assert(take_controls[TK_TONE]==(vox==VOX_MALE ? VOX_FEMALE : VOX_MALE));
    assert(proj.genre*NPIECES+proj.piece==shuffle.order[1]);
    assert(take_controls[TK_TONE]!=vox);
    for(int lane=0;lane<3;lane++)
        assert(proj.par[shuffle_param[lane]]==smart_pick(lane));
    press_for(B_OCTDN,760);
    assert(shuffle.active && shuffle.pos==0 && proj.par[P_PADTONE]==keys && take_controls[TK_TONE]==vox);
    assert(proj.par[P_DR_INST]==bass && proj.par[P_KIT_KICK]==kit);
    press_for(B_PLAY,80);
    assert(!shuffle.active && !en_playing && !en_count_beat && proj.par[P_PADTONE]==tone && take_controls[TK_TONE]==singer);
    assert(!current_dirty() && !current_saved());
    glob.dj=16;
    start_shuffle();
    assert(shuffle.sound==2 && shuffle.patched);
    keys=proj.par[P_PADTONE];bass=proj.par[P_DR_INST];kit=proj.par[P_KIT_KICK];
    press_for(B_OCTUP,800);
    assert(proj.par[P_PADTONE]!=keys && proj.par[P_DR_INST]!=bass && proj.par[P_KIT_KICK]!=kit);
    press_for(B_PLAY,80);
    glob.dj=0;
    start_shuffle();run_ms(3000);
    assert(shuffle.active && en_playing);
    start_shuffle();
    assert(!shuffle.active && en_playing && take_controls[TK_TONE]==singer);
    press_for(B_PLAY,80);
    assert(!en_playing);
    ui.count_bars=1;
    start_shuffle();
    assert(en_count_beat && shuffle.active);
    int outgoing=proj.par[P_TEMPO];
    int outro=0;
    for (int i=0;i<2400 && !shuffle.pos;i++) {
        run_ms(100);
        if (en_part==PART_OUTRO) outro=1;
    }
    run_ms(30);
    printf("Automatic transition %d -> %d BPM\n",outgoing,proj.par[P_TEMPO]);
    check_count(1);
    printf("outro=%d pos=%d playing=%d part=%d active=%d\n",outro,shuffle.pos,en_playing,en_part,shuffle.active);
    assert(outro && shuffle.pos==1 && en_playing && en_part==PART_INTRO && shuffle.active);
    en_band(BAND_ENDING,1);run_ms(24000);
    assert(!en_playing && !shuffle.active && shuffle.pos==1);
    ui.count_bars=2;
    start_shuffle();
    press_for(B_OCTUP,650);
    check_count(2);
    ui.count_bars=4;
    web_enc(EN_PRESET,1);run_ms(80);
    assert(!shuffle.active);
    check_count(4);
    ui.count_bars=0;
    press_for(B_OCTDN,680);
    assert(en_playing && !en_count_beat);
    puts("Count-in disabled: direct start passed");
    puts("Shuffle order, sound recall, count, full Outro, manual ending and long OCT passed");
}
