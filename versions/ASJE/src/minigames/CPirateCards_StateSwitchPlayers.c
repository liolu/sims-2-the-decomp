#include "m2c.h"

M2C_UNK CPirateCards_UpdateSwitchPlayers(s32);
extern s32 gPirateCards;

/* State 6 (+0x2F0, table gPirateStates): passes the turn to the other player. */
void CPirateCards_StateSwitchPlayers(void) {
    CPirateCards_UpdateSwitchPlayers(gPirateCards);
}
