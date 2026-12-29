/* SPDX-License-Identifier: GPL-3.0-only */
/* Live controls are transient. No additional patterns or parameters in flash. */
static const struct { uint8_t steps, clicks; } meters[] = {
    {16,4}, {12,3}, {12,2}, {24,4}, {20,5}, {14,7}
};
volatile uint8_t en_meter, en_feel, en_live, en_live_left, en_live_queue;
static uint8_t trade_half, queued_half;
static uint8_t solo_loop, feel_next, intensity, density, arrangement;
static int base_dynamic = 50;
int en_clicks(void) { return meters[en_meter].clicks; }
static int bar_steps(void) { return meters[en_meter].steps; }
static int click_steps(void) { return bar_steps() / en_clicks(); }

/* The last two bars resolve on the first degree of the piece. Each style
 * supplies a setup degree, turnaround, coordinated hits and solo accents. */
typedef struct {
    uint8_t setup, turn;
    uint16_t lead, finish, riff;
} ending_t;
static const ending_t endings[EN_NGENRE] = {
    {4,5,0x1111,0x0001,0x1155}, /* Classic */
    {4,5,0x9111,0x0041,0x9999}, /* Blues */
    {7,4,0x0505,0x0101,0x5555}, /* Hard */
    {4,5,0x5555,0x0005,0x5555}, /* Punk */
    {6,4,0x0441,0x0001,0x0545}, /* Grunge */
    {2,5,0x1141,0x0001,0x4145}, /* Indie */
    {6,5,0x1441,0x0011,0x1541}, /* Alt */
    {7,5,0x0511,0x0005,0x1555}, /* Garage */
    {4,5,0x5511,0x0011,0x5551}, /* Surf */
    {7,4,0x0101,0x0001,0x1101}, /* Psy */
    {2,5,0x1249,0x0241,0x4925}, /* Prog */
    {4,7,0x4489,0x0009,0x4493}, /* Funk */
    {7,4,0x1911,0x0101,0x1999}, /* Southern */
    {4,5,0x0111,0x0001,0x1111}, /* Folk */
    {6,4,0x1101,0x0101,0x5101}, /* Post */
    {2,4,0x0001,0x0001,0x0101}, /* Shoegaze */
    {4,5,0x1515,0x0011,0x5155}, /* Glam */
    {6,5,0x5551,0x0005,0x5555}, /* Pop punk */
    {6,7,0x3333,0x0103,0x3333}, /* Metal */
    {7,5,0x7777,0x0007,0x7777}, /* Thrash */
    {6,5,0x0101,0x0001,0x0001}, /* Doom */
    {7,4,0x1045,0x0041,0x1145}  /* Stoner */
};
static int end_hit(int st)
{
    const ending_t *e = &endings[chord_genre];
    return ((en_part_bar == en_part_length(PART_OUTRO) ? e->finish : e->lead) >> st) & 1;
}
static int band_level(void)
{
    static const int8_t bias[] = {-20,-5,5,20,-15,10,-10,18};
    int x = base_dynamic;
    if (en_song || (solo_loop && en_part == PART_SOLO)) {
        x += bias[en_part];
        if (en_part == PART_SOLO && en_part_length(PART_SOLO)>1) x += (en_part_bar-1)*14/(en_part_length(PART_SOLO)-1);
        if (en_part == PART_CHORUS && en_part_next == PART_OUTRO) x += 10;
    }
    return x < 0 ? 0 : x > 100 ? 100 : x;
}
static void live_bar(void)
{
    en_feel = feel_next;
    if (en_live_queue) {
        en_live = en_live_queue;
        en_live_queue = 0;
        trade_half = queued_half == 8 ? 8 : 4;
        en_live_left = en_live == LIVE_TRADE ? 2*trade_half : en_live == LIVE_DRUMS ? 4 : 1;
    } else if (en_live_left && !--en_live_left) en_live = 0;
    if (en_part == PART_OUTRO) en_live = en_live_left = en_live_queue = 0;
}
static int guitar_space(void)
{
    return en_live == LIVE_TRADE ? en_live_left > trade_half : en_trio;
}
static int silent_step(void)
{
    return en_live == LIVE_BREAK || (en_live == LIVE_STOP && meter_step != 0);
}
static int grid_beat(void)
{
    return meter_step % click_steps() == 0;
}
static int group_start(void)
{
    return en_meter == 5 ? meter_step == 0 || meter_step == 4 || meter_step == 8 : grid_beat();
}
static int band_drum(int l, int st, int hit)
{
    int t = meter_step, beat = t / click_steps();
    if (silent_step()) return 0;
    if (en_live == LIVE_STOP) return l == L_KICK || l == L_SNARE;
    if (en_live == LIVE_DRUMS) {
        int roll = en_live_left == 1 && t >= bar_steps()-4;
        if (l == L_KICK) return !(t % 4);
        if (l == L_OHAT) return !t && (en_live_left & 1);
        if (l == L_SNARE || l == L_PERC)
            return (roll || ((0xb595u >> st) & 1)) && ((l == L_PERC) == (((t/3 + en_live_left) & 1) != 0));
        return 0;
    }
    if (en_part == PART_OUTRO && en_part_bar > 1)
        return end_hit(st) && (l == L_KICK || (l == L_OHAT && !t) || (l == L_SNARE && t));
    if (par[P_LSRC+l]) return hit;
    if (en_meter) {
        int back = en_meter == 5 ? t == 4 || t == 10 :
                   en_meter == 1 ? beat != 0 : (beat & 1);
        if (l == L_KICK) hit = group_start() && !back;
        else if (l == L_SNARE) hit = grid_beat() && back;
        else if (l == L_HAT) hit = !(t & 1);
        else hit = l == L_OHAT && !t && en_part_bar == 1;
        if (en_part == PART_FILL && t >= bar_steps()-4)
            hit = l == (t < bar_steps()-2 ? L_SNARE : L_PERC);
    }
    if (en_feel && (l == L_SNARE || l == L_HAT || l == L_KICK)) {
        if (l == L_SNARE) hit = en_feel == 1 ? t == bar_steps()/2 : t % 4 == 2;
        if (l == L_HAT) hit = !(t % (en_feel == 1 ? 4 : 1));
        if (l == L_KICK) hit = en_feel == 1 ? !t || t == bar_steps()-4 : !(t % 4);
    }
    if (en_part == PART_SOLO && !en_meter && !en_feel) {
        if (l == L_KICK && en_part_bar > 8) hit |= endings[chord_genre].riff >> st & 1;
        if (en_part_bar >= 5 && (st & 3) == 0 && st && (l == L_HAT || l == L_OHAT))
            hit = l == L_OHAT;
    }
    if (arrangement < 20) {
        if (l == L_CLAP) return !en_meter && st == 8;
        if (l == L_SNARE && !en_meter) return 0;
        if (l == L_KICK) return !t;
        if (l == L_PERC || l == L_OHAT) return 0;
    }
    if (density < 40 && l == L_HAT) return hit && grid_beat();
    if (density >= 80 && l == L_HAT && (t & 3) == 3) hit = 1;
    if (arrangement >= 60 && t == bar_steps()-2 && (l == L_HAT || l == L_OHAT))
        hit = l == L_OHAT;
    return hit;
}
