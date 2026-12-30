#include "m2c.h"

M2C_UNK CPirateCards_ChooseAiDiscard(s32);
extern s32 gPirateCards;

/* Discard of the computer-controlled opponent (+0x2F2 = 0), entry 0 of gPirateDiscardFuncs: calls the automatic
 * card choice. */
void CPirateCards_DiscardAi(void) {
    CPirateCards_ChooseAiDiscard(gPirateCards);
}
