#include "m2c.h"

M2C_UNK CPirateCards_UpdatePlankFall(s32);
extern s32 gPirateCards;

/* Plank stage 3 (table gPiratePlankStages): makes the pirate fall to the water. */
void CPirateCards_PlankStageFall(void) {
    CPirateCards_UpdatePlankFall(gPirateCards);
}
