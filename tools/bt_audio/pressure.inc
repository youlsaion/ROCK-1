/* Single CPU. Only the DMA ISR records losses. One event per rejected block.
 * Keep the first and four latest events until reboot (no flash writes). */
enum { BT_IDLE, BT_INPUT, BT_DRAW, BT_LCD, BT_STORE, BT_BOND, BT_ENCODE, BT_POLL };
static volatile unsigned bt_task, bt_obj, bt_view_id;
static volatile uint32_t bt_last_pop, bt_warm, bt_hot, bt_losses;
static volatile unsigned bt_paint_ms;
static uint32_t bt_relief_at;
static unsigned bt_relief_active(unsigned now)
{
    return now-bt_relief_at<180u;
}
struct loss_event { uint32_t when, context, stall; };
static volatile struct loss_event bt_loss[5];

static void bt_note_depth(unsigned depth, unsigned rejected, uint32_t now, unsigned playing)
{
    if (depth>=2) bt_warm=now;
    if (depth>=4) bt_hot=now;
    if (!rejected) return;
    unsigned n=bt_losses;
    volatile struct loss_event *p=bt_loss+(n?1+((n-1)&3):0);
    p->when=now;
    p->context=bt_task | bt_obj<<8 | bt_view_id<<16 | (!!playing<<24) | (depth<<25);
    p->stall=now-bt_last_pop;
    bt_losses=n+1;
}
static unsigned bt_period(uint32_t now)
{
    if (bt_relief_active(now)) return 220;
    if (now-bt_hot<800u) return 160;
    if (now-bt_warm<450u) return 100;
    return 66;
}
static int bt_quiet_for_store(unsigned active, unsigned audible, uint32_t now)
{
    static uint32_t last_sound;
    if (audible) last_sound=now;
    return !active || (!audible && now-last_sound>=1500u);
}

/* Use the existing packet ring. Clock the radio at SBC rate, with 8 DH5
 * packets of runway. ISR writers own separate records, no locks or I/O. */
#define FM1B_BTA_BUFFER 8u
struct bt_event { uint32_t count,last,peak,when,context; };
static volatile struct bt_event bt_tx_gap,bt_pcm_gap,bt_render_late;
static volatile uint32_t bt_tx_prev,bt_tx_started,bt_song;
static void bt_mark(volatile struct bt_event *e,unsigned ms,unsigned value,unsigned q)
{
    e->count++;
    e->last=ms;
    if (value>e->peak) {
        e->peak=value;
        e->when=ms;
        e->context=(bt_song<<16) | ((q&255u)<<8) | bt_task;
    }
}
static inline void bt_sent_at(unsigned now,unsigned queued)
{
    unsigned elapsed=now-bt_tx_prev;
    if (bt_tx_started && elapsed>=25u) bt_mark(&bt_tx_gap,now,elapsed,queued);
    bt_tx_prev=now;
    bt_tx_started=1;
}
/* Service only when at least two packet intervals have elapsed.
 * This is a foreground hint, never a bypass of ACK or pacing. */
static inline int bt_due(unsigned now,unsigned sent,unsigned last,unsigned depth)
{
    return depth>=8u && now-sent>=18u && now-last>=6u;
}
static void bt_preempt(unsigned now,unsigned cpu,unsigned us)
{
    if (cpu>=76 || us>=10200u) bt_hot=now;
    if (cpu>=69 || us>=9400u) bt_warm=now;
}
