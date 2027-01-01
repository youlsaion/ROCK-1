/* SPDX-License-Identifier: GPL-3.0-only
 * Take controls. Included once from amb.c, after the existing motif engine.
 * Commands and generators run on the audio thread. Never draw from the band
 * random stream for a take, even when VOX is muted or in a solo section. */
static uint16_t tk[TK_N], tk_pending[TK_N];
volatile uint16_t en_take_id[4], en_take_generation;
static uint32_t take_random, take_serial;
static uint8_t take_recall;
static uint8_t vox_hand, vox_keys[32], vox_count;
void en_vox_hand(int enabled) { post(C_TAKE, 2*TK_N, !!enabled); }
static struct {
    float target, glide, vib, bend, fall, onset, vowel, breath;
    float reg, grit, air, rasp, spread, side_ph[2], side_inc[2], side_env[2];
    uint32_t breath_rng;
    float low[3], bp[3], formant[3], wet[3];
    uint32_t hold;
    int ringing;
} vox;

/* Shape only automatic phrases. Manual JAM keeps its exact key and gate.
 * Use octave displacement so passing tones and transposed chords survive. */
static int phrase_note(int note)
{
    int floor=en_part==PART_VERSE ? 55 : en_part==PART_CHORUS ? 65 : 60;
    while (note<floor) note+=12;
    while (note>floor+15) note-=12;
    if (en_part!=PART_CHORUS && vox.hold && note==en_cm_note) return -1;
    return note;
}

/* A gap long enough to take a breath starts a fresh attack. Otherwise
 * approach the new pitch without restarting the old pluck envelope. */
static void take_on(int note, float velocity)
{
    const float target = mtof((float)note) / EN_SR;
    float steps=bar_steps();
    if (!vox_hand) {
        if (en_part!=PART_CHORUS) steps*=ROCK[chord_genre].swing>=25 ? .46f : .58f;
        if (!(en_part_bar&3) || en_part_bar==en_part_length(en_part)) {
            int left=bar_steps()-meter_step;
            steps=fm_minf(steps, left>2 ? left-2 : 1);
        }
    }
    const float length = fm_clampf(step_len * steps, .08f*EN_SR, 2.8f*EN_SR);
    int linked = cm[0].env > .065f && cm[0].inc > 0;
    /* A connected syllable carries the previous breath. Preserve the
     * pitch and timing data used by the sequencer and MIDI export. */
    vox.onset = linked ? .63f : 1.0f;
    if (!linked) vox.breath = 1.0f;
    vox.vowel = (float)((note + (int)(sixteenth & 7u)) % 3) - 1.0f;
    if (!linked) cm[0].inc = target;
    float distance = fm_log2f(fm_maxf(target / cm[0].inc,cm[0].inc / target));
    vox.glide = distance > .5f ? .0020f : .00135f;
    vox.target = target;
    vox.hold = (uint32_t)(length - fm_minf(.035f*EN_SR,.04f*length));
    vox.fall = fm_expf(-.63f / length);
    cm[0].age = 0;
    cm[0].vel = velocity;
}

/* A single singer follows the newest key. Keep duplicate pitches because
 * adjacent keys can snap to the same scale degree. */
static void vox_key(int key, int vel)
{
    if (!vox_hand) return;
    if (vel) {
        if (vox_count >= sizeof vox_keys) return;
        vox_keys[vox_count++] = (uint8_t)key;
    } else {
        int i = 0;
        while (i < vox_count && vox_keys[i] != key) i++;
        if (i == vox_count) return;
        vox_count--;
        if (i < vox_count) {
            for (; i < vox_count; i++) vox_keys[i] = vox_keys[i+1];
            return;
        }
        if (!vox_count) { vox.hold = 0; return; }
        vel = 100;
    }
    en_cm_note = vox_keys[vox_count-1];
    en_cm_count++;
    take_on(en_cm_note, vel * .008f);
    vox.fall = 1.0f;
    vox.hold = 0xffffffffu;
}

static uint32_t take_hash(uint32_t x)
{
    x ^= x >> 16; x *= 0x7feb352du;
    x ^= x >> 15; x *= 0x846ca68bu;
    return x ^ (x >> 16);
}
static void take_reset_voice(void)
{
    take_internal = 0;
    cm_wait = cm_i = cm_sync = cm_k = 0;
    mo_sig = 0xffff; mo_sec = 0xff; mo_h = 0;
    mo_reset();
    cm[0].env = cm[0].ph = cm[0].inc = 0;
    vox.hold = vox.ringing = 0;
    vox.breath = vox.onset = vox.vowel = vox.vib = vox.grit = vox.air = vox.rasp = vox.spread = 0;
    vox.reg = vox.bend = 1.0f;
    vox.breath_rng = 0x513742abu;
    for (int i=0; i<2; i++) {
        vox.side_ph[i] = i ? .68f : .19f;
        vox.side_inc[i] = vox.side_env[i] = 0;
    }
    for (int i=0; i<3; i++)
        vox.low[i] = vox.bp[i] = vox.formant[i] = vox.wet[i] = 0;
    en_cm_level = 0;
    take_random = take_hash(tk[TK_ID] + 1u) | 1u;
    if (vox_hand && vox_count) {
        take_on(vox_keys[vox_count-1], .8f);
        vox.fall = 1.0f;
        vox.hold = 0xffffffffu;
    }
}
static void take_init(void)
{
    vox_hand = vox_count = 0;
    take_serial = 0; take_recall = 0;
    for (int i = 0; i < TK_N; i++) tk[i] = tk_pending[i] = 0;
    for (int i = 0; i < 4; i++) en_take_id[i] = 0;
    take_reset_voice();
}
/* Deterministic touch per event, not random mixer automation. Bounded to
 * +/-10% even at maximum variation, with no change to pitch or timing. */
static float take_touch(int i, unsigned lane)
{
    if (!tk[TK_MODE] || !tk[TK_VAR+i]) return 1.0f;
    uint32_t h = take_hash(tk[TK_ID+i] + 10007u * sixteenth + 7919u * (unsigned)i + 313u * lane);
    const float scale = .70f + .30f * touch_amount();
    return 1.0f + ((float)(h & 65535u) / 32767.5f - 1.0f) * .001f * tk[TK_VAR+i] * scale;
}
static uint16_t take_next(uint32_t basis, uint16_t old)
{
    unsigned next = 1u + take_hash(basis) % 9999u;
    return (uint16_t)(next == old ? next % 9999u + 1u : next);
}
static void take_begin(void)
{
    if (!tk[TK_MODE]) { en_take_generation++; return; }
    uint32_t base = take_hash(++take_serial ^ rng);
    for (int i = 0; i < 4; i++) {
        uint16_t old = tk[TK_ID+i];
        int hold = (take_recall >> i & 1u) || tk[TK_LOCK+i] || !tk[TK_VAR+i] ||
                   (i == 0 && tk[TK_MODE] == TK_SESSION);
        if (!old || !hold) tk[TK_ID+i] = take_next(base+i,old);
        en_take_id[i] = tk[TK_ID+i];
    }
    take_recall = 0;
    take_reset_voice();
    en_take_generation++;
}
void en_take_set(int k, int value)
{
    if ((unsigned)k < TK_N) post(C_TAKE, k, value);
}
void en_take_load(const uint16_t *v)
{
    if (q_w - q_r + TK_N > QN) return;
    for (int i = 0; i < TK_N; i++) post(C_TAKE, TK_N+i, v[i]);
}
static void take_command(int k, int v)
{
    if (k == 2*TK_N) {
        vox_hand = (uint8_t)v;
        vox_count = 0;
        vox.hold = cm_wait = take_internal = 0;
        if (!vox_hand && !tk[TK_MODE]) take_reset_voice();
        return;
    }
    int i = k % TK_N;
    if ((unsigned)v > (i >= TK_ID ? 9999u : i >= TK_LOCK ? 1u :
                       i == TK_TONE ? VOX_COUNT-1u : i == TK_MODE || i == TK_MIX ? 2u : 100u)) v = 0;
    if (k >= TK_N) {
        tk_pending[i] = (uint16_t)v;
        if (i != TK_N-1) return;
        for (int j = 0; j < TK_N; j++) tk[j] = tk_pending[j];
        take_recall = 15;
        for (int j = 0; j < 4; j++) en_take_id[j] = tk[TK_ID+j];
        take_reset_voice();
        if (en_playing) take_begin();
    } else {
        if (i >= TK_ID && !v && en_playing) v = take_next(++take_serial ^ rng,tk[i]);
        tk[i] = (uint16_t)v;
        if (i >= TK_ID) {
            take_recall |= 1u << (i-TK_ID);
            en_take_id[i-TK_ID] = (uint16_t)v;
            if (i == TK_ID) take_reset_voice();
        }
        if (i == TK_MODE && (!v || !en_playing || !tk[TK_ID])) {
            take_reset_voice();
            if (en_playing && v && !tk[TK_ID]) take_begin();
        }
    }
}
static int take_audible(void)
{
    return !vox_hand && en_playing && en_part != PART_INTRO && en_part != PART_OUTRO &&
           en_part != PART_SOLO && !en_live && !en_trio && !en_frozen;
}
static void take_trigger(int note, float vel)
{
    if (!take_audible()) { take_internal = 0; return; }
    cm_trigger(note,vel);
    take_internal = 0;
}
/* Keep a four-bar contour in chord degrees, not absolute pitches. The
 * seed is independent of the verse RNG and the accompaniment. */
static struct {
    uint32_t signature;
    uint8_t main[4], answer[4], offset[4];
} hook;
static void chorus_hook(int st, int32_t sw)
{
    if (!chord_nt || st>=16) return;
    int bar=(en_part_bar-1)&3;
    uint32_t sig=1u+tk[TK_ID]+(tk[TK_VAR]<<14)+(par[P_CM_DENS]<<21);
    if (sig!=hook.signature) {
        hook.signature=sig;
        uint32_t h=take_hash(sig);
        int degree=(h>>8)%3;
        for (int i=0;i<4;i++) {
            h=take_hash(h+i+1);
            if (i==3) degree=hook.main[0];
            else if (i) degree+=degree<=1 ? 1 : degree>=4 ? -1 : (h&1) ? 1 : -1;
            hook.main[i]=degree;
            hook.answer[i]=degree+((degree && (h&2)) ? -1 : 1);
            hook.offset[i]=i==3 || (i && (h>>8)%100>=(unsigned)par[P_CM_DENS]) ?
                0 : ROCK[chord_genre].swing>=25 ? 7 : (h&4) ? 6 : 8;
        }
    }
    int degree=hook.main[bar];
    if (st) {
        if (st==hook.offset[bar]) degree=hook.answer[bar];
        else {
            /* One extra response near the end of the last repeated chorus. */
            if (!en_song || !tk[TK_VAR] || st!=12 ||
                en_part_bar!=en_part_length(PART_CHORUS) || bar_steps()<=12) return;
            int earlier=0;
            for (int i=0;form_at(i)!=PART_END;i++) if (form_at(i)==PART_CHORUS) {
                if (i>form_i) return;
                if (i<form_i) earlier=1;
            }
            if (!earlier) return;
            degree=hook.answer[bar];
        }
    }
    int arp[12], n=cm_ladder(arp);
    if (!n) return;
    int note=arp[degree%n];
    while (note>86) note-=12;
    while (note<54) note+=12;
    float vel=st ? .76f : bar ? .86f : .96f;
    if (expressive() && last_chorus && !en_hold && tk[TK_VAR]) {
        if (st && note<=70 && en_part_bar+2>=en_part_length(PART_CHORUS)) note+=12;
        vel*=1.04f;
    }
    take_internal=1;
    if (sw>0) { cm_wait=sw; cm_pnote=note; cm_pvel=vel; }
    else take_trigger(note,vel);
}
static void take_step(int st, int32_t sw)
{
    if (!take_audible()) return;
    if (en_part==PART_CHORUS) { chorus_hook(st,sw); return; }
    if (en_part==PART_BRIDGE && chord_nt) {
        /* A two-bar call and reply on the third and fifth. */
        int reply=!(en_part_bar&1);
        if (st!=(reply ? 2 : 0) && st!=(reply ? 8 : 6)) return;
        int rung=(reply ? 2 : 1)+(st>=6 ? (reply ? -2 : 1) : 0);
        take_internal=1;
        take_trigger(60+chord_pcs[rung%chord_nt],st>=6 ? .72f : .84f);
        return;
    }
    /* Reuse the built-in Long style, its current chart and its theme memory.
     * Never let an imported legacy patch or manual line take over this slot. */
    uint32_t saved = rng;
    rng = take_random;
    static const uint8_t fields[] = {P_CM_LVL,P_CM_STYLE,P_CM_MOTIF,P_CM_LOCK,P_CM_MAN,P_CM_VU};
    int16_t old[sizeof fields];
    for (unsigned i=0; i<sizeof fields; i++) old[i] = par[fields[i]];
    take_internal = 1;
    par[P_CM_LVL] = 1;
    par[P_CM_STYLE] = CMS_LONG;
    par[P_CM_MOTIF] = tk[TK_VAR];
    par[P_CM_LOCK] = par[P_CM_MAN] = par[P_CM_VU] = 0;
    cm_step(st, sw);
    take_internal = cm_wait > 0;
    for (unsigned i=0; i<sizeof fields; i++) par[fields[i]] = old[i];
    take_random = rng;
    rng = saved;
}
/* Parallel vocal formants, bandwidth-normalised so a narrower band does
 * not create a level spike. Slew at control rate, including on tone changes. */
static void take_filter(float *l, float *r, float *rv, float *echo, uint32_t n)
{
    static const float freq[VOX_COUNT][3] = {
        {.1054f,.164f,.409f},   /* AAH */
        {.0484f,.1125f,.383f},  /* OOH */
        {.036f,.172f,.325f},    /* HUM */
        {.082f,.164f,.36f},    /* MALE: darker, longer tract */
        {.114f,.224f,.439f},    /* FEMALE: brighter, shorter tract */
        {.091f,.207f,.401f},    /* HUSKY */
        {.098f,.191f,.423f}     /* CHOIR */
    };
    static const float wet[VOX_COUNT][3] = {
        {.84f,.56f,.24f}, {.87f,.41f,.14f}, {.78f,.18f,.08f},
        {.98f,.88f,.59f}, {.73f,.79f,.55f}, {.70f,.49f,.46f}, {.85f,.59f,.31f}
    };
    static const float width[3] = {.28f,.17f,.12f};
    const int tone = tk[TK_TONE];
    const float slew = fm_minf(1.0f, (float)n / (.017f * EN_SR));
    /* Narrow the mouth at the onset, open into the vowel and relax.
     * The named vowels stay close to their centre; lead voices alternate
     * brighter and rounder vowels without consuming sequencer randomness. */
    const float vowel = vox.vowel * (tone < VOX_MALE ? .045f : .205f);
    const float relax = vox.hold ? fm_clampf(((float)cm[0].age/EN_SR - .30f)*1.25f,0,1) : 1.0f;
    const float opening = .93f + .16f * en_cm_level - .46f * vox.onset - .24f*relax;
    const float shape[3] = {opening - 1.14f*vowel, 1.0f + vowel + .28f*vox.onset - .085f*relax, 1.0f + .23f*vowel};
    for (int k=0; k<3; k++) {
        float w = vox.formant[k] > 0 ? slew : 1.0f;
        vox.formant[k] += w * (freq[tone][k] * shape[k] - vox.formant[k]);
        vox.wet[k] += w * (wet[tone][k]*width[k] - vox.wet[k]);
    }
    for (uint32_t j = 0; j < n; j++) {
        const float x = l[j];
        float y = .086f*x;
        for (int k = 0; k < 3; k++) {
            vox.low[k] += vox.formant[k]*vox.bp[k];
            vox.bp[k] += vox.formant[k]*(x - vox.low[k] - width[k]*vox.bp[k]);
            y += vox.wet[k]*vox.bp[k];
        }
        /* The second buffer carries only the stereo difference. Keep
         * the resonant tract shared and the mono fold-down phase-safe. */
        const float side = r[j];
        l[j] = y + side;
        r[j] = y - side;
        rv[j] = .25f*y;
        echo[j] = .09f*y;
    }
    vox.ringing = 0;
    for (int k = 0; k < 3; k++) {
        if (vox.low[k]*vox.low[k] + vox.bp[k]*vox.bp[k] < 1e-15f)
            vox.low[k] = vox.bp[k] = 0;
        else vox.ringing = 1;
    }
}
