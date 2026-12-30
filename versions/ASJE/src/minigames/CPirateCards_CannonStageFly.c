#include "m2c.h"

M2C_UNK CPirateCards_UpdateCannonball(s32);
extern s32 gPirateCards;

/* Cannon stage 0 (table gPirateCannonStages): moves the cannonball towards the opponent's score. */
void CPirateCards_CannonStageFly(void) {
    CPirateCards_UpdateCannonball(gPirateCards);
}
