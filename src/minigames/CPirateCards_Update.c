#include "m2c.h"

M2C_UNK CPirateCards_UpdateGame(s32);
extern s32 gPirateCards;

/* Called every frame by menu 16: runs all the pirate card game logic on the single instance gPirateCards. */
void CPirateCards_Update(void) {
    CPirateCards_UpdateGame(gPirateCards);
}
