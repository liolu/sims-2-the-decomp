/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern s32 gScreen;
extern u8 *gPirateCards;
extern s32 gPirateCannonStages[];

/* State 4, cannon card 0x11: moves the cannonball on the other screen, counts down +0x2E8 and calls stage +0x2EE
 * of table gPirateCannonStages. */
void CPirateCards_StateFireCannon(void) {
    volatile s32 fr[3];
    CPirateCards *game;
    s32 *ball;
    s32 timer;
    s32 t;
    ((u8 *) game) = gPirateCards;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    ball = (s32 *) game->effectSprite;
    if (ball != 0) {
        t     = ball[0x60 / 4];
        fr[0] = t;
        ball[0x50 / 4] += t;
        ball  = (s32 *) game->effectSprite;
        t     = ball[0x64 / 4];
        fr[1] = t;
        ball[0x54 / 4] += t;
    }
    timer = game->animTimer;
    if (timer > 0) {
        game->animTimer = timer - 1;
    }
    ((void (*)(void))(gPirateCannonStages[game->effectStage]))();
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}
