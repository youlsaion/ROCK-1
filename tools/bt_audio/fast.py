# Phase 2c. Only patch the throw-away copy, including the host PCM test.
dsp=Path(src+'dsp/amb.c')
s=dsp.read_text()
def swap(old,new):
    global s
    assert s.count(old)==1,old
    s=s.replace(old,new)

# Keep the control cadence even across unaligned sequencer chunks. Specialize
# the normal voice loop so neither FX dispatch nor control code spills into it.
start=s.index('        for (j = 0; j < n; j++) {',s.index('if (FT_TWO(ft)) svf_coefs(v->c2'))
mid=s.index('            amp += (v->smooth_target',start)
end=s.index('        for (j = 0; j < 4; j++) v->ic',mid)
ctl=s[s.index('                float level;',start):mid]
sample=s[mid:end].replace('live_pitch*v->inc[0]','dp').replace('live_pitch*v->inc[1]','dq')
sample=sample.replace('amp += (v->smooth_target - amp) * k->onset;', 'float x;\n            amp += (target - amp) * onset;').replace('v->edge*hit','edge_now*hit')
plain=sample[:sample.index('            if (ft)')] + sample[sample.index('            p += dp;'):]
solo=plain[:plain.index('            if (mix')] + plain[plain.index('            x = (body'):]
swap(s[start:end],'''        for (j = 0; j < n;) {
            uint32_t phase = pad_ctl[i] & 31u;
            uint32_t stop = j + 32u - phase;
            if (stop > n) stop = n;
            pad_ctl[i] += stop-j;
            if (!phase) {
'''+ctl+'''            const float dp = live_pitch*v->inc[0], dq = live_pitch*v->inc[1];
            const float target=v->smooth_target, onset=k->onset, edge_now=v->edge;
            if (ft) for (;j<stop;++j) {
'''+sample+'''            else if (mix>0.0f) for (;j<stop;++j) {
'''+plain+'''            else for (;j<stop;++j) {
'''+solo+'''        }
''')
# Preserve the entire delay history and exactly the same phase additions.
swap('    int k;\n    for (j = 0; j < n; j++) {\n        const float dl = padl[j]', '''    int k;
    if (a == 0.0f) {
        unsigned w=ch_i;
        float u=ch_ph[0],v=ch_ph[1],z=ch_ph[2];
        for (j=0;j<n;++j) {
            unsigned q=(rv_job.pad_w+j)&(PAD_R-1);
            pad_ring[0][q]=ch_buf[0][w]=padl[j];
            pad_ring[1][q]=ch_buf[1][w]=padr[j];
            w=(w+1u)&(CH_N-1u);
            u+=rate[0]; v+=rate[1]; z+=rate[2];
            if (u>=1) u-=1;
            if (v>=1) v-=1;
            if (z>=1) z-=1;
        }
        ch_i=w; ch_ph[0]=u; ch_ph[1]=v; ch_ph[2]=z;
        return;
    }
    for (j = 0; j < n; j++) {
        const float dl = padl[j]''')
# rp may round up to exactly 512. Keep the fraction, mask both indices.
for channel,name in enumerate(('wl','wr')):
    a=s.index('                if (i0 >= (int)CH_N)')
    b=s.index('\n',s.index(name+' +=ch_buf',a))
    swap(s[a:b],f'''                f = rp - (float)i0;
                i0 &= CH_N-1;
                {name} +=ch_buf[{channel}][i0] + (ch_buf[{channel}][(i0+1)&(CH_N-1)] - ch_buf[{channel}][i0]) * f;''')
# Live master with no punch-ins still has to record the stereo repeat ring.
swap("    for (j = 0; j < n; j++) {                   /* the tank's output in, the performance effects */\n        float l = mixl[j] + dk[j] * rv_wl[j]", '''    if (bmode==BM_LIVE && lp_amt_e<=0 && hp_amt_e<=0 && sw_m<=0 && tk_m<=0 &&
        wh_m<=0 && tp_m<=0 && fl_m<=0 && ph_m<=0 && rm_m<=0 && cr_wet<=0) {
        for (j=0;j<n;++j) {
            mixl[j]+=dk[j]*rv_wl[j];
            mixr[j]+=dk[j]*rv_wr[j];
            rb_write(mixl[j],mixr[j]);
        }
    } else for (j = 0; j < n; j++) {
        float l = mixl[j] + dk[j] * rv_wl[j]''')
for fn in ('master_dyn_block','room_job','pad_chorus','pad_bus'):
    swap('static void '+fn+'(', 'static __attribute__((noinline)) void '+fn+'(')
exec(Path('tools/bt_audio/hot.py').read_text())
dsp.write_text(s)
