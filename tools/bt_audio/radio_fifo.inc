/* Single producer (DMA ISR) and single consumer (foreground), one CPU.
 * Drop a whole NEW block on overflow. Never overwrite a block being encoded. */
static int16_t fifo_pcm[8][1024] PLAT_POOL;
static volatile uint32_t fifo_active,fifo_r,fifo_w,fifo_hi,fifo_drop;
static void probe_feed(const int32_t *out, unsigned n)
{
    if (!fifo_active) return;
    unsigned w=fifo_w, depth=w-fifo_r;
#ifdef BT_OBSERVE
    BT_OBSERVE(depth>=8?depth:depth+1,depth>=8 || n!=512);
#endif
    if (depth>=8 || n!=512) { ++fifo_drop; return; }
    int16_t *dst=fifo_pcm[w&7];
    for (unsigned i=0;i<1024;i++) {
        int32_t s=(out[i]+128)>>8;
        dst[i]=(int16_t)(s>32767?32767:s< -32768?-32768:s);
    }
    if (depth+1>fifo_hi) fifo_hi=depth+1;
    RING_PUBLISH();
    fifo_w=w+1;
}
