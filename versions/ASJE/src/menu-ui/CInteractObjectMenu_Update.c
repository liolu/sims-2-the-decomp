/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void State_SetInputLock(void *, int, int);
void CControllerManager_SendMessage(int, int, void *, int);
void Input_ClearKeys(int);
void Game_OpenMenu(void *, int, int, int, int, int);
extern int gPad;
extern CPopupManager *gGame;
extern u8 *gStylus;
extern int gScreen;

/* Reads the stylus in menu 15: sends the actor +0x24 message 0xB (mission) or 0xA (interact), or quits, then
 * reopens menu 12. */
void CInteractObjectMenu_Update(CInteractObjectMenu *self) {
    StylusState *stylus;
    void *player;
    u32 touchX;
    u32 touchY;

    if (*(int *) &self->targetActor == 0) {
        Game_OpenMenu(gGame, 0xC, 1, 0, 0, 0);
        player = self->playerActor;
        if (player != 0) {
            State_SetInputLock(player, 0, 0);
            return;
        }
    }
    ((u8 *) stylus) = gStylus;
    if ((((u32) stylus->touching << 0x1B) >> 0x1F) == 0) {
        return;
    }
    touchX = stylus->x;
    touchY = stylus->y;
    if (touchX >= 0x28 && touchX <= 0x50 && touchY >= 0x3C && touchY <= 0x4B && (u8) self->hasMission != 0) {
        Input_ClearKeys(gPad);
        if (*(int *) &self->playerActor != 0) {
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            State_SetInputLock(self->playerActor, 0, 0);
            CControllerManager_SendMessage(*(int *) &self->targetActor + 0x128, 0xB, self->playerActor, 2);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
        }
        if (*(int *) gGame->requestBottom == 0x32) {
            Game_OpenMenu(gGame, 0xC, 1, 0, 0, 0);
        }
    }
    if (touchX >= 0x28 && touchX <= 0x50 && touchY >= 0x50 && touchY <= 0x5F) {
        Input_ClearKeys(gPad);
        if (*(int *) &self->playerActor != 0) {
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            State_SetInputLock(self->playerActor, 0, 0);
            CControllerManager_SendMessage(*(int *) &self->targetActor + 0x128, 0xA, self->playerActor, 2);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
        }
        if (*(int *) gGame->requestBottom != 0x32) {
            return;
        }
        Game_OpenMenu(gGame, 0xC, 1, 0, 0, 0);
        return;
    }
    if (touchX < 0x28) {
        return;
    }
    if (touchX > 0x50) {
        return;
    }
    if (touchY < 0x64) {
        return;
    }
    if (touchY > 0x73) {
        return;
    }
    Game_OpenMenu(gGame, 0xC, 1, 0, 0, 0);
    player = self->playerActor;
    if (player == 0) {
        return;
    }
    State_SetInputLock(player, 0, 0);
}
