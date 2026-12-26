/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include "../../web/emu/amb_web.c"

static void layout(int voice,int octave)
{
    uint8_t seen[128]={0},nn[4];
    int last=-1;
    ui.jam_voice=voice;ui.jam_oct=octave;
    for (int i=0;i<NKEYS;i++) {
        assert(jam_notes(i,nn)==1);
        int n=nn[0];
        assert(n<=127 && !seen[n]++);
        assert(jam_key_pc(i)==n%12);
        if (voice==JAM_BASS) assert(n<=103);
        int white=(0xab5u>>((5+i)%12))&1;
        if (white) {
            assert((pool_abs()>>(n%12))&1);
            assert(n>last);
            last=n;
        } else if (pool_count(proj.pool)<=7) assert(!((pool_abs()>>(n%12))&1));
    }
}
int main(void)
{
    web_boot();run_ms(UI_SPLASH_MS+1900);
    set_view(V_JAM);ui.jam_mode=0;
    for (int root=0;root<12;root++) for (int mode=0;mode<EN_NMODES;mode++) {
        proj.par[P_ROOT]=root;
        proj.pool=EN_MODE_POOL[mode];
        for (int voice=0;voice<JAM_COUNT;voice++)
            for(int oct=0;oct<5;oct++)layout(voice,oct);
        jam_input_t key;
        int prev=-1;
        uint8_t seen[128]={0};
        for (int i=36;i<=84;i++) {
            jam_external_notes(&key,i,JAM_KEYS,1);
            int n=key.out[0];
            assert(!seen[n]++);
            if ((0xab5u>>(i%12))&1) {
                assert(n>prev && (pool_abs()>>(n%12)&1));
                prev=n;
            }
            jam_external_notes(&key,i,JAM_KEYS,0);assert(key.out[0]==i);
        }
    }
    proj.par[P_ROOT]=4;proj.pool=EN_MODE_POOL[MODE_DORIAN];
    ui.jam_voice=JAM_VOX;ui.jam_oct=2;
    const int keys[]={60,62,64,65,67,69,71,72};
    const int notes[]={64,66,67,69,71,73,74,76};
    ui.count_bars=0;
    web_buttons(1u<<B_REC);run_ms(70);web_buttons(0);run_ms(130);
    assert(jr.recording);
    for (int i=0;i<8;i++) {
        int idx=keys[i]-53;
        web_keys(1u<<idx);run_ms(100);
        assert(en_cm_note==notes[i]);
        web_keys(0);run_ms(70);
        assert((jr_at(i)->key&127)==notes[i] && jr_duration(jr_at(i))>0);
    }
    assert(jr_page[0].h.count==8);
    puts("JAM SCALE: 12 roots, 8 modes, 3 voices, 5 octaves, 27 unique keys, MIDI and recording OK");
}
