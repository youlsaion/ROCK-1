static uint32_t radio_draw_ms;
static void draw_audio_panel(void)
{
    static const char *const labels[]={"OFF","SCANNING...","SELECT DEVICE","NO DEVICES","CONNECTING",
        "PAIRING","SETUP","STREAMING","REFUSED","NO LAST","FAILED","READY"};
    unsigned state=bta_state();
    char name[17]={0},ms[12];
    const char *label=!smk_started?"WAIT":pair_wait && !bti_busy()?"RETRYING...":
        wake_pending?"AUTO WAIT":state==BTA_S_FAILED?(fault_stage?"SETUP FAILED":"NO REPLY"):state<=BTA_S_READY?labels[state]:"?";
    const char *s=0;
    int confirm=confirm_until && !is_due(confirm_until);
    unsigned n=bta_rows();
    int forgetting=selected==n+1u && radio_cfg.valid;
    int scan_row=fifo_active && selected && selected==n;
    int pick=fifo_active && selected && selected<n;
    if (switch_pending) {label="SWITCHING";s=switch_pending==1?"Scan again":"Disconnecting...";}
    else if (forgetting) s=confirm?"SEL again: erase":"Forget all";
    else if (scan_row) {label="NEW SPEAKER";s="Scan again";}
    else if (fifo_active && !selected) s=radio_cfg.last.name;
    else if (pair_wait) s=bta.nmem?bta.mem[0].name:"";
    else if (state==BTA_S_SCANNING) s="Pairing mode...";
    else if (!radio_cfg.enabled) s=radio_cfg.valid?radio_cfg.last.name:"Turn K1 to start";
    else if (!selected) s="Scan again";
    else if (selected<=n) {
        int r=bta_row(fifo_active?selected:selected-1u);
        if(pick) label="SWITCH TO";
        s=r>=0?bta.mem[r].name:bta_dev_name((unsigned)(-1-r));
    } else s="Scan again";
    for (int i=0;i<16 && s[i];i++) name[i]=(unsigned char)s[i]-32u<95u?s[i]:'?';
    cv_begin(240,120,K_BG);
    cv_text(7,4,&FONT_XS,"SETTINGS    /    SELECT TO MOVE",K_DIM);
    cv_text(7,23,&FONT_M,"Bluetooth Audio",K_TEXT);
    cv_text(7,56,&FONT_B,label,K_ACC);
    if (pair_wait) {
        char n[]="1/3"; n[0]+=retries; cv_text(197,56,&FONT_S,n,K_DIM);
    }
    cv_text(7,82,text_w(&FONT_B,name)>220?&FONT_XS:&FONT_B,name,confirm?K_ACC:K_TEXT);
    cv_blit(0,0);
    cv_begin(240,120,K_BG);
    cv_text(7,0,&FONT_XS,radio_error?"SAVE FAILED":forget_pending?"Stop playback to erase":
        switch_pending?"K1 left to cancel":forgetting?"SEL confirm / K2 cancel":
        scan_row?"SEL disconnect & scan":pick?"SEL switch / K2 browse":
        fifo_active?"K2 speaker / SEL switch":pair_wait?"K1 left to cancel":
        state==BTA_S_SCANNING?"Waiting for speakers...":radio_cfg.enabled?"K2 choose / SEL confirm":"K1 right to enable",K_ACC);
    cv_text(7,21,&FONT_XS,radio_dirty && en_playing?"Stop playback to save":radio_dirty && radio_slot>=16 && bti_busy()?"Disconnect to save":radio_dirty?"Saving when idle...":"Wired audio is best for JAM",K_DIM);
    cv_rect(7,44,226,1,K_LINE);
    itoa_u(radio_cfg.lag,ms);
    const char *const top[]={"POWER","DEVICE","MS","AUTO"};
    const char *const bot[]={radio_cfg.enabled?"ON":"OFF","PICK",ms,radio_cfg.automatic?"ON":"OFF"};
    for(int k=0;k<4;k++){
        text_c(30+60*k,54,&FONT_XS,top[k],K_DIM);
        text_c(30+60*k,75,&FONT_B,bot[k],K_TEXT);
    }
    cv_blit(0,120);
}
