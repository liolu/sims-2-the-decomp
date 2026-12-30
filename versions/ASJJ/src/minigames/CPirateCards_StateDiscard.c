/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void CPirateCards_UpdateDiscard(void *, void *);
extern u8 *gPirateCards;
extern void (*gPirateDiscardFuncs[])(void);

/* State 2: the active player must discard a card; calls the local, network or opponent version (table
 * gPirateDiscardFuncs indexed by +0x2F2). */
void CPirateCards_StateDiscard(void) {
    u8 *game   = gPirateCards;
    u8 netRole = game[0x2F4];

    if (netRole == 0) {
        if (game[0x2F1] == 0) {
            CPirateCards_UpdateDiscard(game, game + 0xC0);
            return;
        }
        gPirateDiscardFuncs[game[0x2F2]]();
        return;
    }
    if (game[0x2F1] == 0 && netRole == 1) {
        CPirateCards_UpdateDiscard(game, game + 0xC0);
        return;
    }
    if (game[0x2F1] != 1) {
        return;
    }
    if (game[0x2F4] != 2) {
        return;
    }
    CPirateCards_UpdateDiscard(game, game + 0x188);
}
