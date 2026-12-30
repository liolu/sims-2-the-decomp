/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 *gState;
extern s32 gScreen;
extern GameWorld *gWorld;
extern s32 gGame;

s32 IInteractableMonthly_DoAction(u8 *a, s32 b);
s32 IInteractable_RestoreActions(u8 *a);
s32 IInteractable_SaveActions(u8 *a);
s32 Game_ShowPopup(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void CControllerManager_SendMessage(u8 *obj, s32 kind, u8 *flag, s32 n);
s32 CControllerManager_IsControllerActive(u8 *a, s32 b, s32 c);
s32 CControllerManager_KillByType(u8 *a, s32 b, s32 c);

/* Arcade machine: 0x18 "Insert Coin"needs at least $1 and a free machine, sends message 0xA and offers"Stop"; 0x0C
 * stops the game. Popup 0xA1A if busy. */
s32 CInteractableArcade_DoAction(u8 *self, s32 action) {
    u8 actionId;
    u8 *mod;
    s32 slot;
    s32 moved;
    u8 *entry;

    actionId = self[action + 0x10];
    switch (actionId) {
        case 0x18:
            if ((s32) ((CInteractableArcade *) self)->actor->user == 0) {
                if (*(s32 *) (gState + 0x2000 + 0xf60) >= 1) {
                    if (gScreen == 0) {
                        gScreen = 1;
                    } else {
                        gScreen = 0;
                    }
                    CControllerManager_SendMessage(*(u8 **) (self + 4) + 0x128, 0xa, *(u8 **) (((u8 *) gWorld) + 0xf8), 2);
                    gWorld->player->user                        = ((CInteractableArcade *) self)->actor;
                    ((CInteractableArcade *) self)->actor->user = gWorld->player;
                    if (gScreen == 0) {
                        gScreen = 1;
                    } else {
                        gScreen = 0;
                    }
                    IInteractable_SaveActions(self);
                    slot = ((CInteractableArcade *) self)->actionCount;
                    if (slot > ((CInteractableArcade *) self)->insertIndex) {
                        do {
                            entry = self + (slot - 1);
                            moved = entry[0x10];
                            entry = self + slot;
                            slot -= 1;
                            entry[0x10] = moved;
                        } while (slot > ((CInteractableArcade *) self)->insertIndex);
                    }
                    self[0x10 + ((CInteractableArcade *) self)->insertIndex] = 0xc;
                    ((CInteractableArcade *) self)->insertIndex += 1;
                    ((CInteractableArcade *) self)->actionCount += 1;
                    return 5;
                }
                return 0;
            }
            Game_ShowPopup(gGame, 0xa1a, -1, 0, 0, 1);
            return 0;
        case 0xc:
            if (CControllerManager_IsControllerActive(((u8 *) gWorld->player) + 0xe0, 8, 0) == 0) {
                return 0;
            }
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            CControllerManager_KillByType(((u8 *) gWorld->player) + 0xe0, 8, 0);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            IInteractable_RestoreActions(self);
            return 4;
        default:
            return IInteractableMonthly_DoAction(self, action);
    }
}
