#include "m2c.h"

M2C_UNK CPirateCards_UpdateWirelessDraw(s32);
extern s32 gPirateCards;

/* Entry 2 (wireless) of gPirateDrawFuncs for drawing: handles the touch on the deck or discard pile in network
 * play. */
void CPirateCards_DrawWireless(void) {
    CPirateCards_UpdateWirelessDraw(gPirateCards);
}
