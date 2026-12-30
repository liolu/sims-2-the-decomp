#include "m2c.h"

M2C_UNK CPirateCards_UpdatePlankPuff(s32);
extern s32 gPirateCards;

/* Plank stage 1 (table gPiratePlankStages): waits for the end of the cloud that turns the cards into a pirate. */
void CPirateCards_PlankStagePuff(void) {
    CPirateCards_UpdatePlankPuff(gPirateCards);
}
