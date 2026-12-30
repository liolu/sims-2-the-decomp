#include "m2c.h"

M2C_UNK CPirateCards_UpdatePlay(s32, s32);
extern s32 gPirateCards;

/* Play phase of the second player on the same console: handles the stylus on hand +0x188; entry 1 of
 * gPiratePlayFuncs. */
void CPirateCards_PlayHotSeat(void) {
    CPirateCards_UpdatePlay(gPirateCards, gPirateCards + 0x188);
}
