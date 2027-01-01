/* Volatile for one boot, including across A2DP reconnects. Only the
 * render ISR updates block totals. No divisions or flash writes here. */
static volatile struct {
    uint32_t starts, blocks, playing, dj, run, longest, peak_us, shed;
    uint32_t us_lo, us_hi, pcm_high, sent, dropped, q_high;
} bt_run;
static volatile unsigned bt_peak_song,bt_peak_work;
static inline void bt_account(unsigned us,unsigned playing,unsigned dj,unsigned shed,unsigned depth)
{
    unsigned old=bt_run.us_lo;
    bt_run.us_lo=old+us;
    if (bt_run.us_lo<old) ++bt_run.us_hi;
    ++bt_run.blocks;
    if (playing) ++bt_run.playing;
    if (dj) ++bt_run.dj;
    if (++bt_run.run>bt_run.longest) bt_run.longest=bt_run.run;
    if (us>bt_run.peak_us) {
        bt_run.peak_us=us;
        bt_peak_song=bt_song;
        bt_peak_work=bt_task;
    }
    if (depth>bt_run.pcm_high) bt_run.pcm_high=depth;
    if (shed>=2) ++bt_run.shed;
}
