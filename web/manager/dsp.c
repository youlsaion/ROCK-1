/* SPDX-License-Identifier: GPL-3.0-only */
/* The internal singer bypasses the hardware MIDI port. Read the voice gate
 * only in this offline renderer, without changing FM-1 MIDI behaviour. */
#include "../../firmware/src/dsp/amb.c"
int manager_singing(void)
{
    return vox.hold && take_audible() && tk[TK_MODE] && tk[TK_MIX]!=TK_MUTE &&
        tk[TK_LEVEL] ? (int)fm_clampf(cm[0].vel*100,1,127) : 0;
}
