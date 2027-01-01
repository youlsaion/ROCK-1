#include "bond.inc"
/* Live rows: current, other known peers, scan, forget. Idle: scan,
 * known peers, forget. Only a confirmed choice can release a stream. */
static volatile unsigned switch_pending, switch_back;
static unsigned retries, pair_wait, selected, confirm_until, was_live, ready_once, fault_stage;
static uint32_t retry_at, link_time, wake_at;
static unsigned saved_attempt, wake_pending, wake_count;
static void stop_wake(void) { saved_attempt=wake_pending=wake_count=0; }
static int is_due(uint32_t t) {return (int32_t)(fm1_ms-t)>=0;}
static void attach_audio(void)
{
    if (probe_attached) return;
    uint32_t flags=irq_save();
    fm1_guard_unlock_top();
    bti_attach();
    fm1_guard_lock_top();
    irq_restore(flags);
    probe_attached=1;
}
static void radio_cancel(void)
{
    stop_wake();
    switch_pending=switch_back=0;
    pair_wait=retries=confirm_until=was_live=0;
    ba.rejoin=0;
    if (probe_attached) {
        if (bta_state()==BTA_S_SCANNING) bta_scan(0);
        bta_stop();
        probe_sync();
    }
}
static void radio_connect(int found)
{
    if (bti_busy() || (!found && !radio_cfg.valid)) return;
    bta_start(BTA_MAN);
    saved_attempt=!found;
    retries=selected=fault_stage=0;
    pair_wait=1;
    link_time=fm1_ms;
    retry_at=fm1_ms+7000u;
    if (found) bta_pick_row(probe_index);
    else {
        struct bta_mem *m=bta_mem_of(radio_cfg.last.addr);
        if (m) bta_front((unsigned)(m-bta.mem));
        else bta_remember(radio_cfg.last.addr,radio_cfg.last.name);
        bta.mem[0]=radio_cfg.last;
        bta.page_i=0;
        bta_page(radio_cfg.last.addr);
    }
}
static void radio_scan(void)
{
    if (bti_busy()) return;
    stop_wake();
    pair_wait=retries=selected=fault_stage=probe_index=0;
    bta_start(BTA_MAN);
    bta_scan(1);
}
static unsigned radio_rows(void)
{
    return 1u+bta_rows()+!!radio_cfg.valid;
}
static void radio_choose(void)
{
    if (!radio_cfg.enabled || !smk_started || pair_wait || switch_pending || forget_pending) return;
    unsigned n=bta_rows();
    if (fifo_active) {
        if (!selected || !radio_cfg.valid || bp.stopping) return;
        if (selected<=n) {
            stop_wake();
            /* bta_hangup leaves discovery and session memory intact. */
            switch_pending=selected==n?1u:2u;
            probe_index=selected;
            selected=was_live=confirm_until=ba.rejoin=0;
            bta_hangup();
            probe_sync();
            return;
        }
    } else if (bti_busy()) return;
    stop_wake();
    if (!selected) radio_scan();
    else if (selected<=n) {probe_index=selected-1; radio_connect(1);}
    else if (radio_cfg.valid && selected==n+1u) {
        if (!confirm_until || is_due(confirm_until)) {confirm_until=fm1_ms+3500;return;}
        radio_cancel();
        while (bta.nmem) bta_forget(0);
        memset(&radio_cfg.last,0,sizeof radio_cfg.last);
        radio_cfg.valid=radio_cfg.automatic=radio_cfg.enabled=selected=0;
        forget_pending=1;
        radio_changed_now();
    }
}
static void probe_turn(unsigned k,int delta)
{
    if (!smk_started || forget_pending) return;
    confirm_until=0;
    if (!k) {
        if (delta<0) {
            radio_cancel();
            radio_cfg.enabled=selected=0;
            radio_changed_now();
        } else if (!radio_cfg.enabled || bta.mode==BTA_OFF) {
            attach_audio();
            radio_cfg.enabled=1;
            radio_changed_now();
            if (radio_cfg.valid && radio_cfg.automatic) radio_connect(0);
            else radio_scan();
        }
    } else if (k==1 && radio_cfg.enabled && !switch_pending && !pair_wait &&
               (fifo_active || !bti_busy())) {
        stop_wake();
        unsigned n=radio_rows();
        selected=(selected+(delta>0?1:n-1))%n;
    } else if (k==2) {
        int v=(int)radio_cfg.lag+delta*10;
        radio_cfg.lag=v<0?0:v>500?500:v;
        radio_changed_now();
    } else if (k==3) {
        radio_cfg.automatic=delta>0;
        if (!radio_cfg.automatic) stop_wake();
        radio_changed_now();
    }
}
static void probe_poll(void)
{
    if (!smk_started) return;
    probe_pump();
    if (bt_quiet_for_store(fifo_active,en_playing || en_count_beat || en_out_peak>0.0005f,fm1_ms)
        && (!fifo_active || fifo_w==fifo_r)) {
        bt_task=BT_BOND;
        radio_store();
        bt_task=BT_IDLE;
    }
    if (confirm_until && is_due(confirm_until)) confirm_until=0;
    if (!ready_once && fm1_ms>=3500) {
        ready_once=1;
        if (!probe_attached && radio_cfg.enabled) {
            attach_audio();
            bta_start(BTA_MAN);
            if (radio_cfg.valid && radio_cfg.automatic) radio_connect(0);
        }
    }
    if (!probe_attached) return;
    probe_pump();
    bt_task=BT_POLL;
    bti_poll();
    bt_task=BT_IDLE;
    probe_sync();
    probe_pump();
    if (!radio_cfg.enabled || bta.mode==BTA_OFF) return;
    if (switch_pending) {
        if (bti_busy()) return;
        unsigned action=switch_pending;
        switch_back=action==2 && probe_index<bta_rows();
        switch_pending=ba.rejoin=0;
        if (action==1) radio_scan();
        else if (switch_back) radio_connect(1);
        return;
    }
    if (fifo_active) {
        if (recover_tx(radio_cfg.automatic && radio_cfg.valid && was_live)) {
            bta_hangup();
            probe_sync();
            return;
        }
        if (!was_live || bta.key_new) {
            if (bta.nmem && bta.own_set && (!radio_cfg.valid ||
                !ble_eq(radio_cfg.own,bta.own,6) ||
                !ble_eq((uint8_t*)&radio_cfg.last,(uint8_t*)&bta.mem[0],sizeof radio_cfg.last))) {
                radio_cfg.last=bta.mem[0];
                ble_cpy(radio_cfg.own,bta.own,6);
                radio_cfg.valid=1;
                radio_changed_now();
            }
            bta.key_new=0;
            stop_wake();
            switch_back=selected=confirm_until=0;
            was_live=1;
            pair_wait=retries=0;
        }
        return;
    }
    if (was_live && !bti_busy()) {
        was_live=0;
        selected=0;
        if (radio_cfg.automatic && radio_cfg.valid) {
            saved_attempt=pair_wait=1; retries=0; retry_at=fm1_ms+2500;
        }
    }
    /* A speaker powered up after the initial three pages can still join.
     * No continuous paging, and no paging of unsuccessful new candidates. */
    if (wake_pending && is_due(wake_at) && !bti_busy()) {
        wake_pending=0;
        if (radio_cfg.valid && radio_cfg.automatic) radio_connect(0);
    }
    if (!pair_wait) return;
    if (bti_busy()) {
        if (bta_state()==BTA_S_LINKED || bta_state()==BTA_S_SETUP) fault_stage=1;
        if (fm1_ms-link_time>20000u && !bp.stopping) bta_hangup();
        return;
    }
    if (retries>=2 || !bta.nmem) {
        pair_wait=ba.rejoin=0;
        if (switch_back==1 && radio_cfg.valid && radio_cfg.automatic) {
            switch_back=2; /* Stay muted until the fallback attempt ends. */
            radio_connect(0);
            return;
        }
        switch_back=0;
        if (saved_attempt && radio_cfg.valid && radio_cfg.automatic && wake_count<2) {
            wake_at=fm1_ms+(wake_count?90000u:30000u);
            ++wake_count;
            wake_pending=1;
        }
        return;
    }
    if (ba.rejoin || is_due(retry_at)) {
        retries++;
        link_time=fm1_ms;
        retry_at=fm1_ms+7000u;
        if (!bta_rejoin()) bta_page(bta.mem[0].addr);
    }
}
