#include "m2c.h"

M2C_UNK CPirateCards_UpdateWalkPlank(s32);
extern s32 gPirateCards;

/* State 3 (+0x2F0, table gPirateStates): animates the pirate walking on the plank. */
void CPirateCards_StateWalkPlank(void) {
    CPirateCards_UpdateWalkPlank(gPirateCards);
}
