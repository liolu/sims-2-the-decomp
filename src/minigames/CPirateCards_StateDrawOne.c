#include "m2c.h"

M2C_UNK CPirateCards_UpdateDrawOne(s32);
extern s32 gPirateCards;

/* State 8 (+0x2F0, table gPirateStates): animates a drawn card to the hand. */
void CPirateCards_StateDrawOne(void) {
    CPirateCards_UpdateDrawOne(gPirateCards);
}
