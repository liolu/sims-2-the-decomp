#include "m2c.h"

M2C_UNK CPirateCards_UpdateDeal(s32);
extern s32 gPirateCards;

/* State 7 (+0x2F0, table gPirateStates): animates the dealing of the cards at the start of a round. */
void CPirateCards_StateDeal(void) {
    CPirateCards_UpdateDeal(gPirateCards);
}
