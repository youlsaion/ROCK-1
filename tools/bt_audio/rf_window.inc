/* Single radio IRQ writer. 0xAF is a repeat, not a channel failure.
 * Count only the newest filled RX buffer for errors: rxfreq is shared.
 * During a local TX gap the two nibbles count good and bad replies. */
static volatile uint8_t rf_err[79],rf_gap[79];
static uint32_t rf_sample[79],rf_window,rf_stalls,rf_time,rf_deferred;
/* One bit per RF channel. Never assign a missing ACK to a guessed hop. */
static volatile uint8_t rf_repeat[10];
static uint8_t rf_last_repeat[10];
static uint8_t rf_next[10],rf_wait;
static unsigned rock_rf(unsigned c) {return c<40u?c*2u:(c-40u)*2u+1u;}
static void rf_note(unsigned index,unsigned bad,unsigned stalled)
{
    if (index>=79) return;
    if (bad && rf_err[index]<255) ++rf_err[index];
    if (stalled) {
        unsigned v=rf_gap[index],unit=bad?16u:1u;
        if ((v&(15u*unit))!=15u*unit) rf_gap[index]=(uint8_t)(v+unit);
    }
}
static void rf_finish(const uint16_t *good,const uint8_t *errors,const uint8_t *gaps,
                      unsigned window,unsigned stalls,unsigned now)
{
    if (rf_stalls && !stalls) return;
    rf_window=window;rf_stalls=stalls;rf_time=now;
    for(unsigned i=0;i<79;i++)
        rf_sample[i]=good[i]|((uint32_t)errors[i]<<16)|((uint32_t)gaps[i]<<24);
}
