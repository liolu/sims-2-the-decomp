/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CPirateCards_LoadBackgrounds(s32);
M2C_UNK CPirateCards_InitGame(s32);
extern s32 gPirateCards;

/* Starts the pirate card game: loads the backgrounds of both screens, then creates the deck, hands, texts and
 * sprites. */
void CPirateCards_Start(void) {
    s32 pirateCards;

    pirateCards = gPirateCards;
    CPirateCards_LoadBackgrounds(pirateCards);
    CPirateCards_InitGame(pirateCards);
}
