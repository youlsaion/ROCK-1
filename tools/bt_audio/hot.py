# Keep state local across a chunk. These functions do not call out to other
# readers of the state within the sample loop. Preserve every sample operation.
def localize(name, states, begin, end):
    global s
    a=s.index(begin,s.index('static void '+name+'('))
    b=s.index(end,a)
    orig=body=s[a:b]
    before=after=''
    for f in states:
        var='hot_'+f.split('>')[-1].split('.')[-1]
        before+='    '+('uint32_t' if f in ('noise','vox.breath_rng','cm[0].age','vox.hold') else 'float')+' '+var+'='+f+';\n'
        after+='    '+f+'='+var+';\n'
        body=re.sub(re.escape(f)+r'\b',var,body)
    s=s[:a]+before+body+after+s[b:]
import re
localize('render_hat',['noise','v->ph','v->ph2','v->inc2','v->idx'],'    for (j = 0; j < n; j++) {','    v->x1 = fm_flush')
localize('render_snare',['noise','v->inc'],'    for (j = 0; j < n; j++) {','    v->x1 = fm_flush')
localize('render_drums',['noise','v->x1'],'    for (j = 0; j < n; j++) {','    v->ph = ph;')
localize('render_cm',['cm[0].env','cm[0].vel','cm[0].inc','cm[0].age','cm[0].ph','vox.breath_rng','vox.reg','vox.air','vox.rasp','vox.grit','vox.breath','vox.spread'],'    for (uint32_t j = 0; j < n; j++) {','    en_cm_level = lvl;')
# Isolate the rare choir path from the mono oscillator's register set.
a=s.index('        if (hot_spread > .0001f)')
b=s.index('        const float level = hot_env',a)
choir=s[a:b]
assert 'pair[2]' in choir
body=choir[choir.index('float pair'):choir.rindex('}')].replace('carrier +=','*carrier +=').replace('.32f*carrier','.32f*(*carrier)').replace('side = .17f','return .17f')
swap(choir,'''        if (hot_spread > .0001f)
            side=choir_pair(inc,hot_age,hot_spread,&carrier);
''')
a=s.index('static void render_cm(uint32_t n)\n{')
s=s[:a]+'''static __attribute__((noinline)) float choir_pair(float inc,uint32_t hot_age,float hot_spread,float *carrier)
{
    '''+body+'''}
'''+s[a:]
# A unity gain window stays unity until the next peak. Track enough clean
# samples to flush both the eight subblocks and 64-sample rolling window.
swap('static uint32_t lk_chk;', 'static uint32_t lk_chk, lk_dirty;')
swap('    lk_i = lk_n = lk_si = 0;', '    lk_i = lk_n = lk_si = lk_dirty = 0;')
a=s.index('            lk_cur = fm_minf(lk_cur, gq);')
b=s.index('            if (!(++lk_chk',a)
s=s[:a]+'''            if (gq<1.0f) lk_dirty=2*LK+16;
            if (!lk_dirty) {
                if (++lk_n==8u) {lk_n=0;lk_si=(lk_si+1u)&(LKS-1u);}
                lk_i=(lk_i+1u)&(LK-1u);
            } else {
                --lk_dirty;
'''+s[a:b]+'''            }
'''+s[b:]
# Limit the size of the main loop and the lifetime of spills around FX.
for fn in ('render_cm','render_drums','render_hat','render_snare','render_perc'):
    swap('static void '+fn+'(', 'static __attribute__((noinline)) void '+fn+'(')
# Specialize the output loop on the block-level saturation mode.
a=s.index('    for (j = 0; j < n; j++) {',s.index('    DT(12);',s.index('static void render_chunk(')))
b=s.index('    if (usb_cur)',a)
assert 'soft_sat' in s[a:b] and s[a:b].count('fm_tanhf')==2
s=s[:a]+'    output_pair(out,n,gain);\n'+s[b:]
a=s.index('static void render_chunk(')
s=s[:a]+'''static __attribute__((noinline)) void output_pair(int32_t *restrict out,uint32_t n,float gain)
{
    if (shed3) {
        for (uint32_t j=0;j<n;j++) {
            out[2*j]=(int32_t)(soft_sat(mixl[j]*gain)*8300000.0f);
            out[2*j+1]=(int32_t)(soft_sat(mixr[j]*gain)*8300000.0f);
        }
    } else {
        for (uint32_t j=0;j<n;j++) {
            out[2*j]=(int32_t)(fm_tanhf(mixl[j]*gain)*8300000.0f);
            out[2*j+1]=(int32_t)(fm_tanhf(mixr[j]*gain)*8300000.0f);
        }
    }
}
'''+s[a:]

# The bass cutoff sources are constant throughout one render chunk. Keep
# the first 32-frame boundary exact, then reuse its coefficients.
a=s.index('    for (j = 0; j < n; j++) {',s.index('    i1 = f * (1.0f / EN_SR);',s.index('static void render_bass(uint32_t n)\n{')))
b=s.index('    for (j = 0; j < 4; j++)',a)
loop=s[a:b]
assert 'dr_ctl++' in loop and 'bass_o[j]' in loop
loop=loop.replace('if (!(dr_ctl++ & 31u))','++dr_ctl;\n        if (j==first_ctl)')
low=loop.replace('ft_bass','0').replace('if (bl_on)','if (1)').replace('if (use_body)','if (1)')
s=s[:a]+'''    const uint32_t first_ctl=(0u-dr_ctl)&31u;
    if (!ft_bass && bl_on && use_body) {
'''+low+'''    } else {
'''+loop+'''    }
'''+s[b:]
# Avoid spilling the handover and mix state into the bass voice.
swap('static void render_bass(uint32_t n)\n{','static __attribute__((noinline)) void render_bass(uint32_t n)\n{')

# Only the drum mixer takes this snapshot. dsn already holds the dry pair;
# after the noise stem is mixed the noise pair is dead until the next chunk.
assert s.count("mx_begin(")==2 and s.count("mx_end(")==2
assert s.rindex("nzl[") < s.index("    mx_begin(4, n);")
assert s.rindex("nzr[") < s.index("    mx_begin(4, n);")
swap("static float mx_sv[4][BLK] EN_POOL;", "/* Reuse pre-drum and spent noise buffers. */")
swap("        mx_sv[0][j] = mixl[j];\n        mx_sv[1][j] = mixr[j];\n","")
swap("if ((bus_m & 0x0Fu) || st)              /* (the drums", "if ((bus_m & 0x0Fu) || st || mx_off(4)) /* (the drums")
for i,buf in enumerate(("dsn_l","dsn_r","nzl","nzr")):
    s=s.replace("mx_sv[%d]"%i,buf)
assert "mx_sv" not in s

# Phase 3h. Fold pad merge and sidechain into a single pass on the
# normal playback path. Preserve the noise generator and stems for FX.
swap('    render_noise(n);','''    const int direct = !st && !gate && !bus_m &&
        (vin_m * vn_g <= 0.0f || !en_playing || shed3);
    if (!direct) render_noise(n);''')
a=s.index('    {   /* the pad from a chunk ago')
b=s.index('    DT(7);',a)
s=s[:a]+'''    if (direct) {
        float pl,pr,ps;
        const uint32_t rp=pad_ctr-PAD_D;
        mx_gains(0,&pl,&pr,&ps);
        for (j=0;j<n;j++) {
            const uint32_t q=(rp+j)&(PAD_R-1);
            const float ds=pad_ring[2][q]*ps;
            gg+=(1.0f-gg)*0.04f;
            gg_v[j]=gg;
            dk[j]=1.0f-depth*de;
            de*=duck_dec;
            mixl[j]=(mixl[j]+pad_ring[0][q]*pl)*(dk[j]*gg);
            mixr[j]=(mixr[j]+pad_ring[1][q]*pr)*(dk[j]*gg);
            rsend[j]=(rsend[j]+ds*0.86f)*gg;
            esend[j]=(esend[j]+ds*0.2f)*gg;
        }
        pad_ctr+=n;
        pad_midi_flush();
        gate_g=gg;
        DT(6);
    } else {
'''+s[a:b]+'    }\n'+s[b:]

# Each delay descriptor is private to this room pass. Keep positions
# local across samples and write back only the four updated cursors.
a=s.index('    for (int i=0; i<job->n; ++i)',s.index('void room_job('))
b=s.index('\n}',a)
loop=s[a:b]
before=after=''
for line in ('IN1','IN2','D1L','D1R'):
    before+=f'    dl_t line_{line}=dl[L_{line}];\n'
    loop=loop.replace('&dl[L_'+line+']','&line_'+line)
    after+=f'    dl[L_{line}].i=line_{line}.i;\n'
s=s[:a]+before+loop+'\n'+after+s[b:]

# All four buffers are disjoint at the sole call site. Expose the fixed
# three resonators to the optimizer without changing accumulation order.
assert s.count('take_filter(')==1
takes=Path(src+'dsp/takes.h')
ts=takes.read_text()
a=ts.index('static void take_filter(')
b=ts.index('    vox.ringing = 0;',a)
part=ts[a:b].replace('float *','float *restrict ')
i=part.index('        for (int k = 0; k < 3; k++) {')
j=part.index('        /* The second buffer',i)
body=part[part.index('\n',i)+1:part.index('        }',i)]
takes.write_text(ts[:a]+part[:i]+''.join(body.replace('[k]',f'[{k}]') for k in range(3))+part[j:]+ts[b:])

# Phase 3i. Haze Blanket keeps its phaser active. In the live path
# record dry repeats first, then run the independent all-pass chains
# one channel at a time, with no per-sample dispatch through the other FX.
a=s.index('static void render_chunk(')
s=s[:a]+'''static __attribute__((noinline)) void phase_channel(float *samples, unsigned n, int c)
{
    const float a=ph_a[c];
    float fb=ph_fb[c], z0=ph_z[c][0], z1=ph_z[c][1], z2=ph_z[c][2], z3=ph_z[c][3];
    for (unsigned i=0;i<n;++i) {
        const float x=samples[i];
        float y=x+ph_fbk*fb, v;
        v=a*y+z0; z0=y-a*v; y=v;
        v=a*y+z1; z1=y-a*v; y=v;
        v=a*y+z2; z2=y-a*v; y=v;
        v=a*y+z3; z3=y-a*v; fb=v;
        samples[i]=x+(x*ph_k0+fb*ph_k1-x)*ph_m;
    }
    ph_fb[c]=fb;
    ph_z[c][0]=z0;ph_z[c][1]=z1;ph_z[c][2]=z2;ph_z[c][3]=z3;
}
'''+s[a:]
swap('fl_m<=0 && ph_m<=0 && rm_m<=0','fl_m<=0 && rm_m<=0')
swap('            rb_write(mixl[j],mixr[j]);\n        }','''            rb_write(mixl[j],mixr[j]);
        }
        if (ph_m>0.0f) {
            phase_channel(mixl,n,0);
            phase_channel(mixr,n,1);
            mod_w+=n;
        }''')
# With the delay history flushed to unity, the sum and release
# integrator are fixed points. Preserve the periodic check counter.
a=s.index('            if (!(++lk_chk')
b=s.index('            l = lk_l[lk_i]',a)
s=s[:a]+'''            if (!lk_dirty && lk_sum==(float)LK && lk_rs==1.0f) {
                ++lk_chk;
            } else {
'''+s[a:b]+'''            }
'''+s[b:]

# Phase 3j. A clean lookahead ring stays at unity while the entire
# compressor quartet has headroom. Keep the compressor interpolation,
# original delay (advance before read), meters and counters sample exact.
swap('        float g1 = 1.0f, gs, g0 = cp_g;', '        float g1 = 1.0f, gs, g0 = cp_g, d = 0.0f;')
swap('            float d = 0.0f, gr = 0.0f, lv;', '            float gr = 0.0f, lv;')
swap('        gs = (g1 - g0) * INV[m];', '''        gs = (g1 - g0) * INV[m];
        if (m==4 && cp_slope>0 && !lk_dirty && lk_sum==(float)LK && lk_rs==1.0f &&
            d*cp_make<lk_ceil*.99f && g0>=0 && g0<=1.0f && g1>=0 && g1<=1.0f) {
            uint32_t pos=lk_i;
            float peak=pk_hold, gr=gr_hold;
            for(i=0;i<4;++i) {
                g0+=gs;
                float l=pl[j+i]*g0*cp_make, r=pr[j+i]*g0*cp_make;
                lk_l[pos]=fm_fabsf(l)<64.0f?l:0.0f;
                lk_r[pos]=fm_fabsf(r)<64.0f?r:0.0f;
                pos=(pos+1u)&(LK-1u);
                pl[j+i]=l=lk_l[pos];
                pr[j+i]=r=lk_r[pos];
                gr=fm_flush(fm_maxf(gr*.9998f,0.0f));
                peak=fm_flush(fm_maxf(peak*.9997f,fm_maxf(fm_fabsf(l),fm_fabsf(r))));
            }
            lk_i=pos;
            lk_chk+=4;
            lk_n+=4;
            if(lk_n>=8u){lk_n-=8u;lk_si=(lk_si+1u)&(LKS-1u);}
            gr_hold=gr; pk_hold=peak;
            cp_g=g1; j+=4; continue;
        }''')
