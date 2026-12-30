/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

s32 CControllerManager_GetTopType(void *);
void Sound_Play(s32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
extern s32 gGame;
extern s32 *gState;
extern GameWorld *gWorld;

/* Touch on the Ratarang button: if the player is free, plays sound 0x16F and opens the bandit minigame (menu
 * 0x2A). */
void GPMenu_CRatarangButton_OnTouchStart(GPMenu_CRatarangButton *self) {
    CActor *temp_r0;

    if (*gState & 0x80) {
        return;
    }
    if ((self->flags & 1) != 1) {
        return;
    }
    if (*(s32 *) ((u8 *) self->scale.x + 0x6C) != 0) {
        return;
    }
    temp_r0 = gWorld->player;
    if (temp_r0 == 0) {
        return;
    }
    if (CControllerManager_GetTopType((u8 *) temp_r0 + 0xE0) != 7) {
        return;
    }
    Sound_Play(0x16F);
    Game_OpenMenu(gGame, 0x2A, 1, 0, 0, 0);
}
