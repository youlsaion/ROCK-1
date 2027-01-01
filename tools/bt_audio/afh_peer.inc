/* LMP page zero, bit 35. Bit 32 is EV4, not peripheral AFH. */
static unsigned rock_peer_afh(const uint8_t feat[8])
{
    return !!(feat[4] & 0x08u);
}
/* IRQ 40 writes only at the actual AFH instant. blt.afh_switches is
 * per connection; stale entries are ignored after the counter resets. */
struct rock_switch { uint32_t ms, map[3]; };
static volatile struct rock_switch rock_history[3];
static void rock_applied(unsigned index, unsigned now, const uint32_t words[3])
{
    volatile struct rock_switch *entry=&rock_history[index%3];
    entry->ms=now;
    entry->map[0]=words[0];
    entry->map[1]=words[1];
    entry->map[2]=words[2];
}
