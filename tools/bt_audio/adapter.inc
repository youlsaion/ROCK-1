/* Phase 2 speaker output. */
static volatile unsigned probe_peak, probe_attached, audio_ticks;
static unsigned probe_index, feed_us, feed_blocks;
#define BT_OBSERVE(depth,err) bt_note_depth(depth,err,fm1_ms,en_playing)
#include "radio_fifo.inc"

/* Do not wrap an encoder call in the DMA interrupt. Subtract audio preemption
 * from measured feed time. Other interrupts still contribute to this estimate. */
static void probe_pump(void)
{
    static uint32_t last_service;
    if (!fifo_active) return;
    /* A paint can span multiple radio service intervals. Use the same
     * foreground handoff as bp_poll between LCD transfers. */
    if ((bt_task==BT_DRAW || bt_task==BT_LCD || fifo_w!=fifo_r) &&
        bt_tx_started && !bp.stopping && bti.mode==BTI_M_CONN &&
        bti_st.phase==BTI_INQ_RUN) {
        unsigned sent=bt_tx_prev, now=fm1_ms;
        if (bt_due(now,sent,last_service,bp_mq.w-bp_mq.r)) {
            last_service=bt_warm=now;
            struct fm1_br_frame *f=fm1_br_frame(bti_tab,0);
            if ((f->txbufcntl[0]|f->txbufcntl[1])&1u) bp_tx_service();
            else ++watch.skipped; /* normal IRQ and signalling service continue */
        }
    }
    if (fifo_r==fifo_w) return;
    unsigned outer=bt_task;
    bt_task=BT_ENCODE;
    /* Leave time for radio polling and input even when catching up. */
    unsigned budget=bt_relief_active(fm1_ms) && fifo_w-fifo_r<3 ? 1 :
        fifo_w-fifo_r>=3?4:2;
    for (unsigned k=0;k<budget && fifo_r!=fifo_w;k++) {
        unsigned flags=irq_save(), spent=audio_ticks, t=fm1_ticks();
        irq_restore(flags);
        RING_PUBLISH();
        int live=bt_audio_feed(fifo_pcm[fifo_r&7],512);
        RING_PUBLISH();
        flags=irq_save();
        ++fifo_r;
        unsigned now=fm1_ms, gap=now-bt_last_pop;
        bt_last_pop=now;
        unsigned elapsed=fm1_ticks()-t, interrupted=audio_ticks-spent;
        irq_restore(flags);
        if (!live) break;
        if (gap>=25u) {
            bt_task=outer;
            bt_mark(&bt_pcm_gap,now,gap,fifo_w-fifo_r);
            bt_task=BT_ENCODE;
        }
        unsigned us=elapsed>interrupted?(elapsed-interrupted)/FM1_TICKS_PER_US:0;
        if (us>probe_peak) probe_peak=us;
        feed_us+=us;
        ++feed_blocks;
    }
    bt_task=outer;
}
static void probe_sync(void)
{
    int active=bta.mode!=BTA_OFF && ba.stage==BA_AV_READY && !ba.paused &&
        ba.ch[BA_CH_MEDIA].dcid && bti.mode==BTI_M_CONN && bti_st.phase==BTI_INQ_RUN && !bp.stopping;
    if (!!fifo_active==active) return;
    fifo_active=0;
    RING_PUBLISH();
    fifo_r=fifo_w;
    ba_mlen=ba_mn=ba_pcm_cnt=ba_live=0;
    bt_tx_started=0;
    watch_base();
    bt_relief_at=fm1_ms-180u;
    bt_run.run=0;
    if (active) {
        ++bt_run.starts;
        probe_peak=fifo_hi=fifo_drop=0;
        bt_last_pop=bt_warm=fm1_ms;
        bt_hot=fm1_ms-800u;
        RING_PUBLISH();
        fifo_active=1;
    }
}
static int recover_tx(unsigned automatic)
{
    if (!fifo_active || !bt_tx_started || bp.stopping || fm1_ms-bt_tx_prev<30u) return 0;
    fm1_br_irqs_hold(1);
    unsigned now=fm1_ms, gap=now-bt_tx_prev,q=bp_mq.w-bp_mq.r;
    int action=watch_action(now,gap,q,automatic);
    if (gap>=30u) bt_hot=now;
    if (gap>=60u && q) {
        if (!bt_relief_active(now)) ++watch.relief;
        bt_relief_at=now;
    }
    if (gap>=30u && q) watch_note(now,gap,q);
    if (action) {
        watch.kick_at=now;
        struct fm1_br_frame *f=fm1_br_frame(bti_tab,0);
        if (!((f->txbufcntl[0]|f->txbufcntl[1])&1u)) ++watch.skipped;
        else {
            if(gap>=60u) ++watch.urgent;
            ++watch.kicks;
            /* Never evict an unacknowledged frame or bypass signalling. */
            blt_fill(f,bti_tab);
        }
    }
    int reset=action==2 && bt_tx_prev!=now && now-bt_tx_prev>=1500u;
    if (reset) {++watch.resets;watch.reset_at=now;}
    fm1_br_irqs_hold(0);
    return reset;
}
#include "link.inc"
static void local_ramp(int32_t *out)
{
    static unsigned gain=4096;
    unsigned target=fifo_active && bp.mq_sent>=3 && !bp.stopping ? 0:4096;
    /* Do not blast the local speaker while switching between known peers. */
    if (switch_pending==2 || switch_back) target=0;
    if (gain==4096 && target==4096) return;
    if (!gain && !target) {memset(out,0,1024*sizeof(*out));return;}
    for (unsigned i=0;i<1024;i+=2) {
        gain+=gain<target?1:gain>target?-1:0;
        for (unsigned j=i;j<i+2;j++)
            out[j]=(int32_t)(((int64_t)out[j]*gain)>>12);
    }
}
