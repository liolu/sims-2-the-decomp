/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void CPirateCards_UpdatePlay(void *, void *);
extern u8 *gPirateCards;
extern void (*gPiratePlayFuncs[])(void);

/* State 1: the active player plays cards; calls the local, network or opponent version (table gPiratePlayFuncs
 * indexed by +0x2F2). */
void CPirateCards_StatePlay(void) {
    u8 *p = gPirateCards;
    u8 s4 = p[0x2F4];

    if (s4 == 0) {
        if (p[0x2F1] == 0) {
            CPirateCards_UpdatePlay(p, p + 0xC0);
            return;
        }
        gPiratePlayFuncs[p[0x2F2]]();
        return;
    }
    if (p[0x2F1] == 0 && s4 == 1) {
        CPirateCards_UpdatePlay(p, p + 0xC0);
        return;
    }
    if (p[0x2F1] != 1) {
        return;
    }
    if (p[0x2F4] != 2) {
        return;
    }
    CPirateCards_UpdatePlay(p, p + 0x188);
}
