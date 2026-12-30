/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void CPirateCards_UpdatePlay(void *a, void *b);

extern u8 gPirateCards;
extern u8 gPiratePlayFuncs;

/* State 1: the active player plays cards; calls the local, network or opponent version (table gPiratePlayFuncs
 * indexed by +0x2F2). */
void CPirateCards_StatePlay(void) {
    CPirateCards *game;
    s32 netRole;
    s32 curPlayer;
    s32 idx;
    void (*fn)(void);

    ((u8 *) game) = *(u8 **) &gPirateCards;
    netRole       = game->netRole;
    if (netRole == 0) {
        if (game->curPlayer == 0) {
            CPirateCards_UpdatePlay(game, (u8 *) game + 0xC0);
            return;
        }
        idx = game->opponentMode;
        fn  = ((void (**)(void)) &gPiratePlayFuncs)[idx];
        fn();
        return;
    }
    curPlayer = game->curPlayer;
    if (curPlayer == 0 && netRole == 1) {
        CPirateCards_UpdatePlay(game, (u8 *) game + 0xC0);
        return;
    }
    if (curPlayer != 1) {
        return;
    }
    if (*(volatile u8 *) ((u8 *) &game->netRole) != 2) {
        return;
    }
    CPirateCards_UpdatePlay(game, (u8 *) game + 0x188);
}
