#include "m2c.h"

M2C_UNK CPirateCards_UpdateDiscard(s32, s32);
extern s32 gPirateCards;

/* Discard of the second player on the same console (+0x2F2 = 1): handles the stylus on hand +0x188; entry 1 of
 * gPirateDiscardFuncs. */
void CPirateCards_DiscardHotSeat(void) {
    CPirateCards_UpdateDiscard(gPirateCards, gPirateCards + 0x188);
}
