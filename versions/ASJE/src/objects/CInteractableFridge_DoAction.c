/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern s32 gScreen;
extern GameWorld *gWorld;
extern u8 *gGame;

s32 Game_ShowPopup(void *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 CControllerManager_SendMessage(void *a, s32 b, void *c, s32 d);
s32 IInteractablePlaceable_DoAction(void *, s32);

/* Fridge: 0x0F take food (message 0xA) or 0x10 take a drink (message 0xB), reserving the object for the player.
 * Popup 0xA1A if busy. */
s32 CInteractableFridge_DoAction(CInteractableFridge *self, s32 action) {
    u8 actionId;
    u8 *entry;
    s32 actionIndex;

    actionIndex = action;
    entry       = (u8 *) self + actionIndex;
    actionId    = entry[0x10];
    switch (actionId) {
        case 0xf: {
            if ((s32) self->actor->user == 0) {
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                gWorld->player->user = self->actor;
                self->actor->user    = gWorld->player;
                CControllerManager_SendMessage(((u8 *) self->actor) + 0x128, 0xa, gWorld->player, 2);
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                return 6;
            }
            Game_ShowPopup(gGame, 0xa1a, -1, 0, 0, 1);
            return 0;
        }
        case 0x10: {
            if ((s32) self->actor->user == 0) {
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                gWorld->player->user = self->actor;
                self->actor->user    = gWorld->player;
                CControllerManager_SendMessage(((u8 *) self->actor) + 0x128, 0xb, gWorld->player, 2);
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                return 6;
            }
            Game_ShowPopup(gGame, 0xa1a, -1, 0, 0, 1);
            return 0;
        }
        default:
            break;
    }
    return IInteractablePlaceable_DoAction(self, action);
}
