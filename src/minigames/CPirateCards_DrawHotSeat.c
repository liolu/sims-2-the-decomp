#include "m2c.h"

M2C_UNK CPirateCards_UpdateDraw(s32, s32);
extern s32 gPirateCards;

/* Draw of the second player on the same console: handles the stylus and fills hand +0x188; entry 1 of
 * gPirateDrawFuncs. */
void CPirateCards_DrawHotSeat(void) {
    CPirateCards_UpdateDraw(gPirateCards, gPirateCards + 0x188);
}
