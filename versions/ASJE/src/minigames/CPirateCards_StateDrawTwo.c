#include "m2c.h"

M2C_UNK CPirateCards_UpdateDrawTwo(s32);
extern s32 gPirateCards;

/* State 5 (+0x2F0, table gPirateStates), bottle card number 8: draws two bonus cards. */
void CPirateCards_StateDrawTwo(void) {
    CPirateCards_UpdateDrawTwo(gPirateCards);
}
