/* Main-loop only. No map changes while the link is congested. The radio
 * can remap excluded hops to used channels, so bound changes per window. */
struct rock_afh_state {
    uint8_t stall_hits[10];
    uint32_t targeted;
    uint8_t quiet;
    uint8_t cooldown, cursor, testing, clean;
    uint8_t weak[10],marginal[10];
    uint32_t windows, sparse, changes, last_stalls, mean, candidates;
};
static struct rock_afh_state rock_afh;
static uint32_t rock_score(const uint16_t *good,const uint8_t *errors,const uint8_t *gaps,uint8_t *map,uint32_t stalls)
{
    uint32_t sum=0, used=0, removed=0,total_bad=0;
    uint8_t bad[10]={0};
    unsigned count=stalls-rock_afh.last_stalls;
    unsigned stressed=count!=0,trial=79,correlated=79;
    rock_afh.last_stalls=stalls;
    ++rock_afh.windows;
    rock_afh.candidates=0;
    for(unsigned i=0;i<79;i++) if(bt_afh_used(map,i)) {
        sum+=good[i]; total_bad+=errors[i]; ++used;
    }
    rock_afh.mean=used?sum/used:0;
    if (rock_afh.mean<16u || used<BT_AFH_MIN) {
        rock_afh.quiet=0;
        ++rock_afh.sparse;
        for(unsigned i=0;i<10;i++) rock_afh.weak[i]=rock_afh.marginal[i]=rock_afh.stall_hits[i]=0;
        return 0;
    }
    for(unsigned i=0;i<79;i++) if(bt_afh_used(map,i)) {
        unsigned bit=1u<<(i&7), b=i>>3, prev=rock_afh.weak[b]&bit;
        unsigned score=good[i]*used*100u;
        /* Reject link-wide noise as evidence against any one channel.
         * Two windows of outlying RX errors or an extreme stalled outlier.
         * 79*255 errors, 79*65535 good: products below fit uint32_t. */
        unsigned e=errors[i], n=good[i]+e;
        unsigned outlier=e>=4u && n>=12u && e*5u>=n &&
            e*(sum+total_bad)>2u*total_bad*n;
        unsigned severe=outlier && stressed && (gaps[i]>>4)>=2u && e*2u>=n;
        /* One conservative trial per new link, only after repeated
         * stalls in two windows with the same below-average channel. */
        if(used==79u && count>=2u && score<sum*80u) {
            if ((rock_afh.marginal[b]&bit) && (trial==79 || good[i]<good[trial])) trial=i;
            rock_afh.marginal[b]|=bit;
        } else rock_afh.marginal[b]&=(uint8_t)~bit;
        /* Require actual local RX evidence in two stressed windows
         * plus low useful throughput. A silent gap alone has no channel. */
        if(stressed && score<sum*85u && ((gaps[i]>>4) || (rf_last_repeat[b]&bit))) {
            if ((rock_afh.stall_hits[b]&bit) && (correlated==79 || good[i]<good[correlated]))
                correlated=i;
            rock_afh.stall_hits[b]|=bit;
        } else rock_afh.stall_hits[b]&=(uint8_t)~bit;
        if(outlier || score<sum*(stressed?55u:45u)) {
            rock_afh.weak[b]|=bit;
            if(prev || severe || (stressed && score<sum*20u && rock_afh.mean>=24u)) {
                bad[b]|=bit;
                ++rock_afh.candidates;
            }
        } else rock_afh.weak[b]&=(uint8_t)~bit;
    }
    /* Excluded channels cannot be measured passively. Re-open just one,
     * in rotation, and require two healthy windows. Give a partially
     * observed first window a chance unless the evidence is decisive. */
    if (rock_afh.testing) {
        unsigned i=rock_afh.testing-1u, e=errors[i], n=good[i]+e;
        unsigned bit=1u<<(i&7), b=i>>3;
        if ((e>=3 && e*10u>=n) || (gaps[i]>>4)>=2u ||
            (rock_afh.clean && good[i]*used*100u<sum*55u)) {
            map[b]&=(uint8_t)~bit;
            rock_afh.weak[b]&=(uint8_t)~bit;
            rock_afh.marginal[b]&=(uint8_t)~bit;
            rock_afh.testing=0;
            rock_afh.cooldown=36;
            ++rock_afh.changes;
            return 1;
        }
        if (++rock_afh.clean>=3) rock_afh.testing=0;
    }
    if (!rock_afh.candidates && correlated<79 && used>BT_AFH_MIN &&
        !rock_afh.testing && used>=72) {
        trial=correlated;
        ++rock_afh.targeted;
    }
    if(!rock_afh.candidates && trial<79 && !rock_afh.testing) {
        bad[trial>>3]|=(uint8_t)(1u<<(trial&7));
        rock_afh.candidates=1;
    }
    while(removed<(total_bad?2u:6u) && used>BT_AFH_MIN && removed<rock_afh.candidates) {
        unsigned worst=79;
        for(unsigned i=0;i<79;i++)
            if(bt_afh_used(bad,i) && (worst==79 || good[i]<good[worst])) worst=i;
        if(worst==79) break;
        unsigned b=worst>>3;
        uint8_t mask=(uint8_t)~(1u<<(worst&7));
        rock_afh.stall_hits[b]&=mask; rock_afh.marginal[b]&=mask;
        bad[b]&=mask; map[b]&=mask; rock_afh.weak[b]&=mask;
        ++removed; --used;
    }
    /* A single quiet window between bursts is not a recovery signal. */
    if (count || removed || total_bad*200u>=sum) rock_afh.quiet=0;
    else if (rock_afh.quiet<3) ++rock_afh.quiet;
    if(removed) {
        ++rock_afh.changes;
        if(rock_afh.testing && !bt_afh_used(map,rock_afh.testing-1u)) rock_afh.testing=0;
        if(rock_afh.cooldown<12) rock_afh.cooldown=12;
    } else if(used<79) {
        if(rock_afh.cooldown) --rock_afh.cooldown;
        if(!rock_afh.cooldown && !rock_afh.testing && rock_afh.quiet>=3) {
            for(unsigned k=0;k<79;k++) {
                unsigned i=rock_afh.cursor;
                rock_afh.cursor=(i==78?0:i+1);
                if(bt_afh_used(map,i)) continue;
                rock_afh.stall_hits[i>>3]&=(uint8_t)~(1u<<(i&7));
                map[i>>3]|=(uint8_t)(1u<<(i&7));
                rock_afh.testing=i+1;
                rock_afh.clean=0;
                rock_afh.cooldown=12;
                ++rock_afh.changes;
                return 1;
            }
        }
    }
    return removed;
}
