static void draw_radio_test(void)
{
    static const char *const labels[]={"OFF","SCANNING","FOUND","NO DEVICES","CONNECTING",
        "LINKED","SETUP","STREAMING","REFUSED","NO LAST","FAILED","READY"};
    unsigned state=bta_state();
    char name[17]={0};
    if (state!=BTA_S_OFF && probe_index<bta.n) {
        const char *s=bta_dev_name(probe_index);
        for (int i=0;i<16 && s[i];i++) name[i]=(unsigned char)s[i]-32u<95u?s[i]:'?';
    }
    cv_begin(240,120,RGB(8,5,16));
    cv_text(6,4,&FONT_B,"BT AUDIO / TEST",K_ACC);
    cv_text(6,28,&FONT_B,!smk_started?"WAIT":state<=BTA_S_READY?labels[state]:"?",K_TEXT);
    cv_text(6,54,&FONT_S,name,K_TEXT);
    cv_text(6,81,&FONT_XS,"K1+ Scan    K2 Select    K3+ Link",K_DIM);
    cv_text(6,100,&FONT_XS,"K4 Stop    /    Local audio stays on",K_DIM);
    cv_blit(0,0);
    cv_begin(240,120,RGB(8,5,16));
    health_value(6,6,"CPU %",plat_cpu_pct(),health.limited);
    health_value(124,6,"XRUN",plat_xruns(),plat_xruns()!=0);
    health_value(6,29,"SBC us",probe_peak,probe_peak>1161);
    health_value(124,29,"LATE",plat_late(),0);
    health_value(6,52,"Q MAX",bp.mq_hi,bp.mq_hi>=BP_MQ);
    health_value(124,52,"Q DROP",bp.mq_drop,bp.mq_drop!=0);
    health_value(6,75,"PCM HI",fifo_hi,fifo_hi>=7);
    health_value(124,75,"PCM LOST",fifo_drop,fifo_drop!=0);
    cv_text(6,98,&FONT_XS,smk_ready()?"BLE MIDI ON":"BLE MIDI IDLE",K_ACC);
    cv_blit(0,120);
}
