/* Observe local radio handoffs, not remote playback. The IRQ and main-loop
 * handoffs already serialize through the BR interrupt mask. */
static volatile struct {
    uint32_t good,bad,busy,flow,rep,drop;
    uint32_t peak[10],count,kicks,resets,flow_total,rep_total;
    uint32_t held, first_full, full_span, full_count, skipped, slow, very_slow;
    uint32_t silence, max_silence, peak_silence, repeat_gaps, quiet_gaps, flow_gaps;
    uint32_t relief, urgent, catchups;
    uint32_t latched,kick_at,reset_at;
} watch;
/* Both hardware buffers occupied when a media packet was due.
 * Span ends at the next handoff, not an estimate of over-air loss. */
static inline void watch_busy(unsigned now)
{
    if (!watch.held) {watch.first_full=now;watch.held=1;}
}
static void watch_base(void)
{
    watch.good=bp.good; watch.bad=bp.bad; watch.busy=bp.mq_busy;
    watch.drop=bp.mq_drop; watch.flow=watch.flow_total; watch.rep=watch.rep_total;
    watch.silence=watch.held=watch.latched=0;
}
static void watch_note(unsigned now,unsigned gap,unsigned q)
{
    unsigned silence=now-bp.last_good_ms;
    if (silence>gap) silence=gap;
    if (silence>watch.silence) watch.silence=silence;
    if (silence>watch.max_silence) watch.max_silence=silence;
    if (!watch.latched) {watch.count++; watch.latched=1;}
    if (gap<=watch.peak[0]) return;
    watch.peak_silence=watch.silence;
    watch.peak[0]=gap; watch.peak[1]=now; watch.peak[2]=q;
    watch.peak[3]=bp.good-watch.good; watch.peak[4]=bp.bad-watch.bad;
    watch.peak[5]=bp.mq_busy-watch.busy; watch.peak[6]=watch.flow_total-watch.flow;
    watch.peak[7]=watch.rep_total-watch.rep; watch.peak[8]=bp.mq_drop-watch.drop;
    watch.peak[9]=bt_song;
}
static void watch_sent(unsigned now,unsigned q)
{
    if (bt_tx_started) {
        unsigned gap=now-bt_tx_prev;
        if (gap>=30u) {
            watch_note(now,gap,q);
            if(watch.silence>=25u) ++watch.quiet_gaps;
            if(watch.rep_total!=watch.rep) ++watch.repeat_gaps;
            if(watch.flow_total!=watch.flow) ++watch.flow_gaps;
            if(gap>=60u) ++watch.catchups;
        }
        if (gap>=50u) ++watch.slow;
        if (gap>=100u) ++watch.very_slow;
        if (watch.held) {
            unsigned span=now-watch.first_full;
            if(span>=20u) ++watch.full_count;
            if(span>watch.full_span) watch.full_span=span;
        }
    }
    watch_base();
    bt_sent_at(now,q);
}
static int watch_action(unsigned now,unsigned gap,unsigned q,unsigned automatic)
{
    if (gap<30u || !q) return 0;
    if (gap>=1500u && q>=32u && automatic &&
        (!watch.resets || now-watch.reset_at>=60000u)) return 2;
    /* A long hold gets more frequent opportunities once the engine
     * releases a buffer. Never replace a packet still owned by hardware. */
    return now-watch.kick_at>=(gap>=100u ? 4u : gap>=60u ? 8u : 20u);
}
