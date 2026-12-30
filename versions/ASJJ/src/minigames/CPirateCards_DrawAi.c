#include "m2c.h"

M2C_UNK CPirateCards_ChooseAiDraw(s32);
extern s32 gPirateCards;

/* Draw of the computer-controlled opponent, entry 0 of gPirateDrawFuncs: chooses between the deck and the discard
 * pile. */
void CPirateCards_DrawAi(void) {
    CPirateCards_ChooseAiDraw(gPirateCards);
}
