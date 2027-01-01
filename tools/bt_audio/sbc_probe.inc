#include "br/bt_sbc.c"
static struct bt_sbc_ctx test_ctx;
static int16_t test_pcm[256] __attribute__((aligned(4)));
static uint8_t test_frame[128];
static volatile unsigned test_bytes,test_peak;
static void probe_feed(const int32_t *o,uint32_t n){
    static int started;
    if(!started){bt_sbc_init(&test_ctx,44100,53,1,0);started=1;}
    uint32_t t=fm1_ticks();
    for(uint32_t i=0;i+128<=n;i+=128){
        for(int j=0;j<256;j++)test_pcm[j]=(int16_t)((o[2*i+j]+128)>>8);
        test_bytes+=bt_sbc_encode(&test_ctx,test_pcm,test_frame);
    }
    t=fm1_ticks()-t;
    if(t>test_peak)test_peak=t;
}
