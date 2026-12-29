/* SPDX-License-Identifier: GPL-3.0-only */
/* The audio thread owns the markers. B is inclusive. Capture the position
 * after the A downbeat, including remaining chord holds, not just its label. */
volatile uint16_t en_loop_a, en_loop_b;
volatile uint8_t en_train_bpm;
static struct {
    uint8_t start,goal,step,reps,passes,replaying;
    uint8_t form,bar,section,slot,pg,degree,remaining,intro,kind;
    uint8_t walk[128]; /* up to 256 bars of generated Verse harmony */
} practice;

static void practice_clear(void)
{
    en_loop_a=en_loop_b=0;
    practice.passes=practice.replaying=0;
    if (en_train_bpm) { en_train_bpm=0; tempo_set(); }
}

static void practice_control(int cmd,int value)
{
    switch (cmd) {
    case BAND_TRAIN_START: if (value>=70 && value<=190) practice.start=value; break;
    case BAND_TRAIN_GOAL: if (value>=70 && value<=190) practice.goal=value; break;
    case BAND_TRAIN_STEP: if ((unsigned)value<=20) practice.step=value; break;
    case BAND_TRAIN_REPS: if (value>=1 && value<=8) practice.reps=value; break;
    case BAND_CLEAR_AB: practice_clear(); return;
    case BAND_MARK_A:
        if (!en_playing || !en_song || !bars || en_ext || shuffle_transport || en_ending || en_extend) return;
        practice_clear();
        practice.form=form_i; practice.bar=en_part_bar; practice.section=en_part;
        practice.slot=part_pos; practice.pg=pg_i; practice.degree=deg;
        practice.kind=part_count?part_kinds[part_pos]:pg_on?pg_kind[pg_i]:0;
        practice.remaining=hr_left; practice.intro=opening;
        en_loop_a=bars;
        return;
    case BAND_MARK_B:
        if (en_loop_a && !en_loop_b && bars>=en_loop_a && bars-en_loop_a<256)
            en_loop_b=bars;
        return;
    default: return;
    }
    practice.passes=0;
    if (en_train_bpm) { en_train_bpm=0; tempo_set(); }
}

static void practice_return(void)
{
    bars=en_loop_a-1;
    sixteenth=bars*16u;
    opening=practice.intro;
    form_i=practice.form;
    pat_next=part_pattern(practice.section);
    part_enter(practice.section);
    en_part_bar=practice.bar;
    if (practice.slot<part_count) part_pos=practice.slot;
    if (!part_count && pg_on && practice.pg<pg_len) en_prog_pos=pg_i=practice.pg;
    chord_to(practice.degree%nsteps);
    hr_left=practice.remaining+1;
    change_pending=0;
    practice.replaying=1;
    if (practice.step) {
        int bpm=en_train_bpm;
        if (!bpm) bpm=practice.start;
        else if (++practice.passes>=practice.reps) {
            practice.passes=0;
            bpm+=practice.step;
        }
        en_train_bpm=bpm>practice.goal ? practice.goal : bpm;
        tempo_set();
    }
}
