/* SPDX-License-Identifier: GPL-3.0-only */
/* The internal singer bypasses the hardware MIDI port. Read the voice gate
 * only in this offline renderer, without changing FM-1 MIDI behaviour. */
#define ROCK_MANAGER_MIX
static float monitor[8]={1,1,1,1,1,1,1,1};
#include "../../firmware/src/dsp/amb.c"

/* Manual JAM replaces the corresponding automatic instrument. */
__attribute__((used,visibility("default")))
void monitor_mix(int drums,int bass,int keys,int voice,int jam,int mask)
{
    for (int t=0;t<4;t++) monitor[t]=drums*.01f;
    monitor[TR_DRONE]=monitor[TR_ACID]=(mask&4 ? jam : bass)*.01f;
    monitor[TR_PAD]=(mask&2 ? jam : keys)*.01f;
    monitor[TR_CM]=(mask&1 ? jam : voice)*.01f;
}
int manager_singing(void)
{
    return vox.hold && take_audible() && tk[TK_MODE] && tk[TK_MIX]!=TK_MUTE &&
        tk[TK_LEVEL] ? (int)fm_clampf(cm[0].vel*100,1,127) : 0;
}
