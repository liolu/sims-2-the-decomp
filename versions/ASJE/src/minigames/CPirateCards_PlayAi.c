#include "m2c.h"

M2C_UNK CPirateCards_ChooseAiPlay(s32);
extern s32 gPirateCards;

/* Play phase of the computer-controlled opponent, entry 0 of gPiratePlayFuncs: runs the automatic choice of cards
 * to play. */
void CPirateCards_PlayAi(void) {
    CPirateCards_ChooseAiPlay(gPirateCards);
}
