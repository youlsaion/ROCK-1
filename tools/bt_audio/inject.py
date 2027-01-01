from pathlib import Path
import sys,shutil
if not Path('.device-stage').is_file():
 raise SystemExit('Requires tools/build.py staging')
mode='fit'
def patch(f,a,b):
 p=Path(f)
 s=p.read_text()
 assert a in s,a
 p.write_text(s.replace(a,b))
up=Path('tools/bt_audio/base')
src='firmware/src/'
hal=Path('firmware/hal')
br=hal/'br'
shutil.copytree(up/'bt/br',br)
for f in ['ble_vm.c','ble_vm.h']:
 if (up/'bt/ble'/f).exists():shutil.copyfile(up/'bt/ble'/f,hal/'ble'/f)
shutil.copyfile(up/'bsp/chip/fm1_bredr.h',hal/'fm1_bredr.h')
patch('tools/build.py','    report = memory_report(img, syms)','    report = memory_report(img, syms)\n    print(report)')
patch('tools/build.py','"-Ibuild/gen"]','"-Ibuild/gen", "-Ifirmware/hal/br", "-Ifirmware/hal/ble", "-Itools/bt_audio/base/bsp/chip"]')
audio=(up/'device/bt_own_audio.c').read_text()
glue='#define EN_HALF 512u\n#define HALF_FRAMES EN_HALF\nstatic void fm1_irq_unmask(uint32_t n){FM1_ICFG(n)|=1u<<((n&7u)*4u);}\n#define PLAT_POOL __attribute__((section(".pool")))\n'+audio[:audio.index('/* ---- what is kept')].replace('*t = OWN_TRIMS;', '*t = (struct ble_rf_trims){{11,11},{1,7,4,7,11,1,7},{0},{0}};')
shutil.copyfile('tools/bt_audio/radio_fifo.inc',src+'radio_fifo.inc')
patch(br/'bt_acl.c','int bt_audio_feed(const int32_t *q15_pcm','int bt_audio_feed(const int16_t *q15_pcm')
patch(br/'bt_page.c','    bp_mq.w++;','    RING_PUBLISH();\n    bp_mq.w++;')
glue+=Path('tools/bt_audio/adapter.inc').read_text()
if mode in ('fit','room'):
 glue='#define BP_MQ_ATTR PLAT_POOL\n#define BA_ATTR PLAT_POOL\n'+glue
 patch(br/'bt_acl.c','static struct bt_sbc_ctx ba_sbc;', 'static struct bt_sbc_ctx ba_sbc IN_POOL;')
 patch(src+'dsp/amb.c','static const int DL_LEN[L_N]',"""#if EN_COMPACT_ROOM
/* Keep line lengths and indices unchanged for the five live delay lines. */
static const int DL_LEN[L_N] = {[L_PRE]=PRE_LP,[L_IN1]=DS(142),[L_IN2]=DS(107),[L_D1L]=DS(4453),[L_D1R]=DS(4217)};
#define DL_TOTAL (PRE_LP + DS(142) + DS(107) + DS(4453) + DS(4217))
#else
static const int DL_LEN[L_N]""")
 patch(src+'dsp/amb.c','/* The lines are stored', '#endif\n/* The lines are stored')
 for name in ['gfx.c','app/ui.c']:
  patch(src+name,'gd = f->data + f->off[gi];','gd = f->data + f->off[gi]; uint32_t pos=0, left=0, alpha=0;')
  patch(src+name,'uint32_t a = gd[gy * bpr + gx / 2u];',"""if (!left) {
                    alpha = (gd[pos/2] >> ((1-(pos&1))*4)) & 15;
                    ++pos;
                    if (alpha==0 || alpha==15) {
                        left = (gd[pos/2] >> ((1-(pos&1))*4)) & 15;
                        ++pos;
                    }
                } else --left;
                uint32_t a = alpha;""")
  patch(src+name,'a = (gx & 1u) ? (a & 15u) : (a >> 4);','(void)bpr;')
 patch('tools/build.py','        raise SystemExit("build: gen_font.py failed")','        raise SystemExit("build: gen_font.py failed")\n    subprocess.run([sys.executable,"tools/bt_audio/pack.py",str(GEN/"felucca_font.h")],check=True)')
 exec(Path('tools/bt_audio/fast.py').read_text())
 if mode=='room':sys.exit()
if mode.startswith('lean'):
 glue='#define BP_MQ 12u\n#define BP_MQ_ATTR __attribute__((section(".pool")))\n'+glue
Path(src+'radio_probe.inc').write_text(glue)
patch(src+'main.c','#include "smk_ble.inc"','#include "smk_ble.inc"\n#include "radio_probe.inc"')
patch(src+'app/main_fm1.c','        smk_poll();','        smk_poll();\n        probe_poll();')
patch(src+'app/main_fm1.c','    us = (fm1_ticks() - t0) / FM1_TICKS_PER_US;','    probe_feed(o, HALF_FRAMES);\n    us = (fm1_ticks() - t0) / FM1_TICKS_PER_US;')

for local in ['link.inc','bond.inc','pressure.inc']:
 shutil.copyfile('tools/bt_audio/'+local,src+local)
# Only the two main-thread LCD transfer paths service the encoder between draws.
patch(src+'main.c','#include "gfx.c"','static void probe_pump(void);\n#include "pressure.inc"\n#include "gfx.c"')
patch(src+'gfx.c','    cv_scanlines(y,','    probe_pump();\n    cv_scanlines(y,')
fm=src+'app/main_fm1.c'
patch(fm,'    en_dbg.in_audio = 0;', '    audio_ticks+=fm1_ticks()-t0;\n    en_dbg.in_audio = 0;')
patch(src+'app/ui.c','if (health.limited && plat_ms()-health.last_draw < 50u)',
 'if ((fifo_active && (fifo_w!=fifo_r || plat_ms()-health.last_draw<bt_paint_ms)) || (health.limited && plat_ms()-health.last_draw < 50u))')
patch(src+'usb.c','usb.tel_req = usb.sysex[4] == 5u','usb.tel_req = usb.sysex[4] == 6u ? 7u : usb.sysex[4] == 5u')
patch(fm,'if (r == 3u || r == 4u','if (r == 7u || r == 3u || r == 4u')
patch(fm,'else if (r==6u) {','''else if (r==7u) {
            w[0]=fm1_ms; w[1]=bta_state(); w[2]=fifo_active; w[3]=probe_peak;
            w[4]=feed_us; w[5]=feed_blocks; w[6]=fifo_w-fifo_r; w[7]=fifo_hi;
            w[8]=fifo_drop; w[9]=bp_mq.w-bp_mq.r; w[10]=bp.mq_hi;
            w[11]=bp.mq_drop; w[12]=bp.mq_sent; w[13]=bp.bad; w[14]=bp.nobuf;
            w[15]=bp.mq_busy;
        }
        else if (r==6u) {''')
patch(fm,'f[3] = r==6u ?', 'f[3] = r==7u ? 0x4c : r==6u ?')

# Don't let display decimation lock every paint onto the same parity.
for token in ['ui.frame % 2u','ui.frame % 4u == 0u','!(ui.frame%3)']:
 patch(src+'app/ui.c',token,'(!fifo_active && ui.frame % 2u)' if token=='ui.frame % 2u' else '(fifo_active || '+token+')')

patch(fm,'    probe_feed(o, HALF_FRAMES);','    probe_feed(o, HALF_FRAMES);\n    local_ramp(o);')
patch(fm,'    project_start(plat_seed());','    radio_load();\n    project_start(plat_seed());')
exec(Path('tools/bt_audio/ui_patch.py').read_text())

# Service pending PCM only outside flash-critical regions, with XIP restored.
patch(src+'main.c','            fm1_wdt_feed();\n                while ((uint32_t)(fm1_ticks() - t0) < 2500u',
 '            fm1_wdt_feed();\n                probe_pump();\n                while ((uint32_t)(fm1_ticks() - t0) < 2500u')
patch(src+'main.c','    return fl_write(off, src, n);','    int rc=fl_write(off, src, n);\n    probe_pump();\n    return rc;')
patch(src+'app/plat_fm1.c','    r = (uint32_t)st_save(obj, src, len);','''    unsigned outer=bt_task;
    probe_pump();
    bt_obj=obj; bt_task=BT_STORE;
    r = (uint32_t)st_save(obj, src, len);
    bt_task=outer; bt_obj=0;
    probe_pump();''')
patch(fm,'        smk_poll();','        probe_pump();\n        smk_poll();')
patch(fm,'                ui_frame();','''                probe_pump();
                bt_view_id=ui.fx_menu?128u+ui.fx_page:ui.view;
                bt_task=BT_INPUT;
                ui_frame();
                bt_task=BT_IDLE;
                probe_pump();''')
patch(fm,'            ui_input_only();','            bt_task=BT_INPUT;\n            ui_input_only();\n            bt_task=BT_IDLE;')
for line in ['lcd_blit(x, y, cv_w, cv_h, cv_px);','lcd_blit(x, y + r0, cv_w, cv_h - r0, cv_px + r0 * cv_w);']:
 patch(src+'gfx.c',line,'{ unsigned outer=bt_task; bt_task=BT_LCD; '+line+' bt_task=outer; probe_pump(); }')
patch(src+'usb.c','usb.tel_req = usb.sysex[4] == 6u','usb.tel_req = usb.sysex[4] == 7u ? 8u : usb.sysex[4] == 6u')
patch(fm,'if (r == 7u || r == 3u','if (r == 8u || r == 7u || r == 3u')
patch(fm,'else if (r==7u) {','''else if (r==8u) {
            uint32_t flags=irq_save();
            w[0]=bt_losses;
            for (i=0;i<5;i++) {
                w[1+3*i]=bt_loss[i].when;
                w[2+3*i]=bt_loss[i].context;
                w[3+3*i]=bt_loss[i].stall;
            }
            irq_restore(flags);
        }
        else if (r==7u) {''')
patch(fm,'f[3] = r==7u ?', 'f[3] = r==8u ? 0x4d : r==7u ?')

# Phase 3 diagnostic snapshot, one boot, read only. Never reset on query.
shutil.copyfile('tools/bt_audio/soak.inc',src+'soak.inc')
patch(src+'main.c','#include "pressure.inc"','#include "pressure.inc"\n#include "soak.inc"')
patch(br/'bt_page.c','        bp.mq_drop++;','        bp.mq_drop++; ++bt_run.dropped;')
patch(br/'bt_page.c','    bp.mq_sent++;','    bp.mq_sent++; ++bt_run.sent;')
patch(br/'bt_page.c','    if (bp_mq.w - bp_mq.r > bp.mq_hi)','    if (bp_mq.w - bp_mq.r > bt_run.q_high) bt_run.q_high=bp_mq.w-bp_mq.r;\n    if (bp_mq.w - bp_mq.r > bp.mq_hi)')
patch(fm,'    en_dbg.halves++;','    if (fifo_active) bt_account(us,en_playing,shuffle.active,en_shed_level,fifo_hi);\n    en_dbg.halves++;')
patch(src+'usb.c','usb.tel_req = usb.sysex[4] == 7u','usb.tel_req = usb.sysex[4] == 8u ? 9u : usb.sysex[4] == 7u')
patch(fm,'if (r == 8u || r == 7u','if (r == 9u || r == 8u || r == 7u')
patch(fm,'else if (r==8u) {','''else if (r==9u) {
            uint32_t flags=irq_save();
            w[0]=fm1_ms; w[1]=bt_run.starts; w[2]=bt_run.blocks; w[3]=bt_run.playing;
            w[4]=bt_run.dj; w[5]=bt_run.run; w[6]=bt_run.longest; w[7]=bt_run.peak_us;
            w[8]=bt_run.us_lo; w[9]=bt_run.us_hi; w[10]=bt_run.shed; w[11]=bt_run.pcm_high;
            w[12]=bt_losses; w[13]=bt_run.sent; w[14]=bt_run.dropped; w[15]=bt_run.q_high;
            irq_restore(flags);
        }
        else if (r==8u) {''')
patch(fm,'f[3] = r==8u ?', 'f[3] = r==9u ? 0x4e : r==8u ?')

# Phase 3b. USB snapshot 09, no flash writes. Distinct ISR and foreground writers.
patch(br/'bt_page.c','    bp.mq_sent++; ++bt_run.sent;', '''    bp.mq_sent++; ++bt_run.sent;
    bt_sent_at(fm1_ms,bp_mq.w-bp_mq.r);''')
patch(fm,'    en_dbg.halves++;','''    if (fifo_active) bt_preempt(fm1_ms,audio_cpu_pct,us);
    en_dbg.halves++;''')
patch(fm,'            en_dbg.late++;','''            if (fifo_active) bt_mark(&bt_render_late,fm1_ms,en_dbg.last_us,fifo_w-fifo_r);
            en_dbg.late++;''')
patch(src+'usb.c','usb.tel_req = usb.sysex[4] == 8u','usb.tel_req = usb.sysex[4] == 9u ? 10u : usb.sysex[4] == 8u')
patch(fm,'if (r == 9u || r == 8u','if (r == 10u || r == 9u || r == 8u')
patch(fm,'else if (r==9u) {','''else if (r==10u) {
            uint32_t flags=irq_save();
            w[0]=fm1_ms;
            for (i=0;i<3;i++) {
                volatile struct bt_event *e=i==0?&bt_render_late:i==1?&bt_pcm_gap:&bt_tx_gap;
                w[1+i*5]=e->count; w[2+i*5]=e->last; w[3+i*5]=e->peak;
                w[4+i*5]=e->when; w[5+i*5]=e->context;
            }
            irq_restore(flags);
        }
        else if (r==9u) {''')
patch(fm,'f[3] = r==9u ?', 'f[3] = r==10u ? 0x4f : r==9u ?')

# Place the observer after bp and before the media handoff.
shutil.copyfile('tools/bt_audio/stall.inc',src+'stall.inc')
patch(br/'bt_page.c','static void bp_media_load(', '#include "stall.inc"\nstatic void bp_media_load(')
patch(br/'bt_page.c','bt_sent_at(fm1_ms,','watch_sent(fm1_ms,')
patch(br/'bt_page.c','            bp.bad++;','            bp.bad++;\n            if ((stat>>8)==0xAFu) ++watch.rep_total;')
patch(br/'bt_page.c','            bp.good++;\n            bp_good_note(f);\n            bp.last_good_ms = fm1_ms;\n            if (FELUCCA_BT_DIAG)', '''            bp.good++;
            bp_good_note(f);
            bp.last_good_ms = fm1_ms;
            if ((llid==1u || llid==2u) && len && !(hdr & 4u)) ++watch.flow_total;
            if (FELUCCA_BT_DIAG)''')
patch(src+'usb.c','usb.tel_req = usb.sysex[4] == 9u','usb.tel_req = usb.sysex[4] == 10u ? 11u : usb.sysex[4] == 9u')
patch(fm,'if (r == 10u || r == 9u','if (r == 11u || r == 10u || r == 9u')
patch(fm,'else if (r==10u) {','''else if (r==11u) {
            uint32_t flags=irq_save();
            w[0]=fm1_ms; w[1]=watch.count; w[2]=watch.kicks; w[3]=watch.resets;
            w[4]=watch.flow_total; w[5]=watch.rep_total;
            for (i=0;i<10;i++) w[6+i]=watch.peak[i];
            irq_restore(flags);
        }
        else if (r==10u) {''')
patch(fm,'f[3] = r==10u ?', 'f[3] = r==11u ? 0x50 : r==10u ?')

# Phase 3d: keep the 8 packet playout lead, extend only congestion headroom.
page=br/'bt_page.c'
shutil.copyfile('tools/bt_audio/adaptive.inc',br/'adaptive.inc')
patch(page,'#define BP_MQ 40u','#define BP_MQ 56u')
patch(page,'#define BP_CH_SEC 30u','#define BP_CH_SEC 10u')
patch(page,'static int bp_media_queue(','''static unsigned rock_qw,rock_qr;
static int bp_media_queue(''')
patch(page,'k = bp_mq.w % BP_MQ;', 'k = rock_qw; rock_qw = k+1u==BP_MQ ? 0u : k+1u;')
patch(page,'uint32_t q = bp_mq.r % BP_MQ,','uint32_t q = rock_qr,')
patch(page,'    bp_mq.r++;','    rock_qr = q+1u==BP_MQ ? 0u : q+1u;\n    bp_mq.r++;')
patch(page,'bp_mq.r = bp_mq.w, bp.mq_off = 0;', 'rock_qr=rock_qw; bp_mq.r = bp_mq.w, bp.mq_off = 0;')
patch(page,'static void bp_afh_assess(', '#include "adaptive.inc"\nstatic void bp_afh_assess(')
patch(page,'    if (bt_afh_classify(ch, bp.afh_map))','''    if (bp.stopping || blt.w!=blt.r || bp_mq.w-bp_mq.r>14u || fm1_ms-bp.last_good_ms>30u)
        return;
    if (rock_classify(ch,bp.afh_map,watch.count))''')
patch(page,'    bp.afh_map[9] = 0x7Fu;\n    bp.afh_on = FELUCCA', '''    bp.afh_map[9] = 0x7Fu;
    rock_afh=(struct rock_afh_state){0};
    rock_afh.last_stalls=watch.count;
    bp.afh_on = FELUCCA''')
patch(src+'usb.c','usb.tel_req = usb.sysex[4] == 10u','usb.tel_req = usb.sysex[4] == 11u ? 12u : usb.sysex[4] == 10u')
patch(fm,'if (r == 11u || r == 10u','if (r == 12u || r == 11u || r == 10u')
patch(fm,'else if (r==11u) {','''else if (r==12u) {
            w[0]=fm1_ms; w[1]=BP_MQ; w[2]=bp.afh_on; w[3]=rock_peer_afh(bp.feat);
            w[4]=rock_afh.windows; w[5]=rock_afh.sparse; w[6]=rock_afh.changes;
            w[7]=blt.afh_switches; w[8]=rock_afh.mean; w[9]=rock_afh.candidates;
            w[10]=0;
            for(i=0;i<79;i++) w[10]+=bt_afh_used(bp.afh_map,i);
            w[11]=blt.afh_state; w[12]=bp.mq_hi; w[13]=bp.mq_drop;
            w[14]=bp_mq.w-bp_mq.r; w[15]=watch.count;
        }
        else if (r==11u) {''')
patch(fm,'f[3] = r==11u ?', 'f[3] = r==12u ? 0x51 : r==11u ?')

# Phase 3e: use the same peripheral capability bit in the scheduler and USB.
shutil.copyfile('tools/bt_audio/afh_peer.inc',br/'afh_peer.inc')
patch(page,'#include "bt_afh.c"','#include "afh_peer.inc"\n#include "bt_afh.c"')
patch(page,'byte 4 bit 0:', 'byte 4 bit 3:')
patch(page,'!(bp.feat[4] & 1u)','!rock_peer_afh(bp.feat)')
patch(page,'uint8_t feat[8];','uint8_t feat[8],feat_seen;')
patch(page,'    if (op == BTL_FEATURES_RES && r->len >= 9u)','''    if (op == BTL_FEATURES_RES && r->len >= 9u) bp.feat_seen=1;
    if (op == BTL_FEATURES_RES && r->len >= 9u)''')
patch(page,'        bp.feat[i] = 0;','        bp.feat[i] = 0;\n    bp.feat_seen=0;')
patch(br/'bt_ltx.c','        blt.afh_switches++;','''        rock_applied(blt.afh_switches,fm1_ms,blt.afh_words);
        blt.afh_switches++;''')
patch(src+'usb.c','usb.tel_req = usb.sysex[4] == 11u','usb.tel_req = usb.sysex[4] == 12u ? 13u : usb.sysex[4] == 11u')
patch(fm,'if (r == 12u || r == 11u','if (r == 13u || r == 12u || r == 11u')
patch(fm,'else if (r==12u) {','''else if (r==13u) {
            w[0]=fm1_ms;
            w[1]=w[2]=0;
            for(i=0;i<8;i++) w[1+i/4]|=(uint32_t)bp.feat[i]<<(8*(i%4));
            uint32_t flags=irq_save();
            w[3]=(blt.afh_switches&0xffffffu) | ((uint32_t)bp.feat_seen<<24);
            for(i=0;i<3;i++){
                w[4+4*i]=rock_history[i].ms;
                w[5+4*i]=rock_history[i].map[0];
                w[6+4*i]=rock_history[i].map[1];
                w[7+4*i]=rock_history[i].map[2];
            }
            irq_restore(flags);
        }
        else if (r==12u) {''')
patch(fm,'f[3] = r==12u ?', 'f[3] = r==13u ? 0x52 : r==12u ?')

# Phase 3f. Sample errors at the RX event. Evaluate outside the radio mask,
# keep the published map unchanged until the signalling queue is safe.
shutil.copyfile('tools/bt_audio/rf_window.inc',br/'rf_window.inc')
patch(page,'static void bp_good_note(', '#include "rf_window.inc"\nstatic void bp_good_note(')
patch(page,'        bp.type_n[type]++;','''        bp.type_n[type]++;
        if(!k && (stat>>8)==0xAFu && bt_tx_started && bp_mq.w!=bp_mq.r &&
           fm1_ms-bt_tx_prev>=30u) {
            unsigned index=f->rxfreq&127u;
            if(index<79u) {
                unsigned ch=rock_rf(index);
                rf_repeat[ch>>3]|=(uint8_t)(1u<<(ch&7));
            }
        }
        if (!k && (stat>>8)!=0xAFu)
            rf_note(f->rxfreq&127u,(stat>>8)!=0x8Fu,
                    bt_tx_started && bp_mq.w!=bp_mq.r && fm1_ms-bt_tx_prev>=30u);''')
patch(page,'        bp.nobuf++;','''        bp.nobuf++;
        if ((stat>>8)==0x8Fu && bt_tx_started && bp_mq.w!=bp_mq.r && fm1_ms-bt_tx_prev>=30u)
            rf_note(f->rxfreq&127u,0,1);''')
text=page.read_text()
a=text.index('static void bp_afh_assess(')
b=text.index('#endif',a)
patch(page,text[a:b],'''static void rock_try_map(void)
{
    if (!rf_wait || bti.mode!=BTI_M_CONN || bp.stopping ||
        blt.afh_state!=BLT_AFH_NONE || blt.w!=blt.r || bp_mq.w-bp_mq.r>14u ||
        (int32_t)(fm1_ms-bp.last_good_ms)>30) return;
    for(unsigned i=0;i<10;i++) bp.afh_map[i]=rf_next[i];
    rf_wait=0;
    bp_afh_send(1);
}
static void bp_afh_assess(const uint16_t *ch,const uint8_t *errors,const uint8_t *gaps)
{
    if (!bp.afh_on || !rock_peer_afh(bp.feat) || !bp.setup_in || !bp.setup_out || bp.stopping) return;
    /* Never score a trial against a window from the old hop map. */
    if (rf_wait || blt.afh_state!=BLT_AFH_NONE) return;
    unsigned stalls=watch.count;
    rf_finish(ch,errors,gaps,rock_afh.windows+1u,stalls-rock_afh.last_stalls,fm1_ms);
    for(unsigned i=0;i<10;i++) rf_next[i]=bp.afh_map[i];
    rf_wait=!!rock_score(ch,errors,gaps,rf_next,stalls);
    rock_try_map();
    if(rf_wait) ++rf_deferred;
}
''')
patch(page,'    uint16_t ch[80];','    uint16_t ch[80];\n    uint8_t errors[79],gaps[79];')
patch(page,'        bp.ch_good[i] = 0;\n    }','''        bp.ch_good[i] = 0;
        if(i<10u){rf_last_repeat[i]=rf_repeat[i];rf_repeat[i]=0;}
        errors[rock_rf(i)]=rf_err[i]; gaps[rock_rf(i)]=rf_gap[i];
        rf_err[i]=rf_gap[i]=0;
    }''')
patch(page,'    bp_afh_assess(ch);','    bp_afh_assess(ch,errors,gaps);')
patch(page,'    rock_afh.last_stalls=watch.count;','''    rock_afh.last_stalls=watch.count;
    rf_wait=rf_window=rf_time=rf_stalls=rf_deferred=0;
    for(i=0;i<10;i++) rf_last_repeat[i]=rf_repeat[i]=0;
    for(i=0;i<79;i++) {rf_err[i]=rf_gap[i]=0;rf_sample[i]=0;}''')
patch(page,'    bp_tx_service();\n    ba_poll();','    bp_tx_service();\n    ba_poll();\n    if(rf_wait) rock_try_map();')
patch(src+'usb.c','usb.tel_req = usb.sysex[4] == 12u','usb.tel_req = (usb.sysex[4]>=13u && usb.sysex[4]<=19u) ? usb.sysex[4]+1u : usb.sysex[4] == 12u')
patch(fm,'if (r == 13u || r == 12u','if ((r>=14u && r<=20u) || r == 13u || r == 12u')
patch(fm,'else if (r==13u) {','''else if (r>=14u && r<=20u) {
            w[0]=rf_window; w[1]=rf_time; w[2]=rf_stalls; w[3]=rf_deferred;
            for(i=0;i<12;i++){
                unsigned ch=(r-14u)*12u+i;
                w[4+i]=ch<79u?rf_sample[ch]:0;
            }
        }
        else if (r==13u) {''')
patch(fm,'f[3] = r==13u ?', 'f[3] = (r>=14u && r<=20u) ? 0x53+r-14u : r==13u ?')

# Phase 3i: yield during long paints on the foreground only. Keep the
# canvas intact until the last LCD DMA completes. No second framebuffer.
gfx=src+'gfx.c'
patch(gfx,'static void cv_begin(','''static void bt_draw_yield(void)
{
    if (bt_task==BT_DRAW || bt_task==BT_LCD) probe_pump();
}
static void cv_begin(''')
patch(gfx,'    lcd_sync();                     /* the last blit','    lcd_sync();\n    bt_draw_yield();                 /* the last blit')
patch(gfx,'        x += f->adv[gi];','        x += f->adv[gi];\n        bt_draw_yield();')
patch(gfx,'        uint16_t *p = cv_px + r * cv_w,','        if (!((r-r0)&14u)) bt_draw_yield();\n        uint16_t *p = cv_px + r * cv_w,')
patch(gfx,'lcd_blit(x, y, cv_w, cv_h, cv_px);','bt_strip(x,y,cv_h,cv_px);')
patch(gfx,'lcd_blit(x, y + r0, cv_w, cv_h - r0, cv_px + r0 * cv_w);','bt_strip(x,y+r0,cv_h-r0,cv_px+r0*cv_w);')
patch(gfx,'static void cv_blit(','''static void bt_strip(unsigned x,unsigned y,unsigned h,const uint16_t *pixels)
{
    while(h) {
        unsigned rows=bt_paint_ms && h>24u?24u:h;
        lcd_blit(x,y,cv_w,rows,pixels);
        h-=rows;
        if(!h) break;
        y+=rows;
        pixels+=rows*cv_w;
        bt_draw_yield();
    }
}
static void cv_blit(''')
patch(page,'#define BLT_NOTE_BUSY() (bp.mq_busy++)',
      '#define BLT_NOTE_BUSY() (watch_busy(fm1_ms),bp.mq_busy++)')
patch(src+'usb.c','usb.sysex[4]<=19u','usb.sysex[4]<=20u')
patch(fm,'if ((r>=14u && r<=20u)','if (r==21u || (r>=14u && r<=20u)')
patch(fm,'else if (r>=14u && r<=20u) {','''else if (r==21u) {
            uint32_t flags=irq_save();
            w[0]=fm1_ms; w[1]=watch.full_count; w[2]=watch.full_span;
            w[3]=watch.skipped; w[4]=watch.slow; w[5]=watch.very_slow;
            w[6]=bt_run.peak_us; w[7]=bt_peak_song; w[8]=bt_peak_work;
            w[9]=rock_afh.quiet; w[10]=rock_afh.cooldown; w[11]=rock_afh.testing;
            w[12]=bt_run.sent; w[13]=bt_run.dropped; w[14]=bt_losses; w[15]=watch.count;
            irq_restore(flags);
        }
        else if (r>=14u && r<=20u) {''')
patch(fm,'f[3] = (r>=14u','f[3] = r==21u ? 0x5a : (r>=14u')

# Phase 3j recovery telemetry uses a new page, keeping 3i fields stable.
patch(src+'usb.c','usb.sysex[4]<=20u','usb.sysex[4]<=21u')
patch(fm,'if (r==21u || (r>=14u','if (r==22u || r==21u || (r>=14u')
patch(fm,'else if (r==21u) {','''else if (r==22u) {
            uint32_t flags=irq_save();
            w[0]=fm1_ms; w[1]=watch.max_silence; w[2]=watch.peak_silence;
            w[3]=watch.repeat_gaps; w[4]=watch.quiet_gaps; w[5]=watch.flow_gaps;
            w[6]=watch.relief; w[7]=watch.urgent; w[8]=watch.catchups;
            w[9]=rock_afh.targeted; w[10]=watch.resets; w[11]=watch.full_span;
            w[12]=watch.peak[0]; w[13]=watch.peak[3]; w[14]=watch.peak[4]; w[15]=watch.count;
            irq_restore(flags);
        }
        else if (r==21u) {''')
patch(fm,'f[3] = r==21u ?', 'f[3] = r==22u ? 0x5b : r==21u ?')
