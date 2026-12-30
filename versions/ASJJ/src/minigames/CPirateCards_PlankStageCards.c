#include "m2c.h"

M2C_UNK CPirateCards_UpdatePlankCards(s32);
extern s32 gPirateCards;

/* Plank stage 0 (table gPiratePlankStages): moves the played cards up then slides them towards the plank. */
void CPirateCards_PlankStageCards(void) {
    CPirateCards_UpdatePlankCards(gPirateCards);
}
