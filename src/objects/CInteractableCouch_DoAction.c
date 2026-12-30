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
void IInteractable_SaveActions(void *);
void IInteractable_RestoreActions(void *);
void IInteractable_RefreshHud(void *);
s32 CControllerManager_IsControllerActive(void *, s32, s32);
void CControllerManager_KillByType(void *, s32, s32);

/* Seat or couch: 9 sit (message 0xA), 0x0B sleep (message 0xB), 0x0A get up and restore the actions. Popup 0xA1A
 * if busy. */
s32 CInteractableCouch_DoAction(CInteractableCouch *self, s32 action) {
    u8 *actionPtr;
    u8 actionId;
    u8 *bytes;
    s32 slot;
    s32 insertPos;
    u8 *entry;
    s32 moved;

    bytes     = ((u8 *) self);
    actionPtr = (u8 *) self + 0x10 + action;
    actionId  = *actionPtr;
    if (actionId == 9 || actionId == 0xb) {
        if ((s32) self->actor->user == 0) {
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            gWorld->player->user = self->actor;
            self->actor->user    = gWorld->player;
            if (*actionPtr == 9) {
                CControllerManager_SendMessage(((u8 *) self->actor) + 0x128, 0xa, gWorld->player, 2);
            } else {
                CControllerManager_SendMessage(((u8 *) self->actor) + 0x128, 0xb, gWorld->player, 2);
            }
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            IInteractable_SaveActions(self);
            slot      = self->actionCount;
            insertPos = self->insertIndex;
            while (slot > insertPos) {
                entry = bytes + (slot - 1);
                moved = entry[0x10];
                entry = bytes + slot;
                slot -= 1;
                entry[0x10] = moved;
                insertPos   = self->insertIndex;
            }
            entry             = bytes + insertPos;
            entry[0x10]       = 0xa;
            self->insertIndex = self->insertIndex + 1;
            self->actionCount = self->actionCount + 1;
            return 5;
        }
        Game_ShowPopup(gGame, 0xa1a, -1, 0, 0, 1);
        return 0;
    } else if (actionId == 0xa) {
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
        IInteractable_RefreshHud(self);
        return 6;
    }
    return IInteractablePlaceable_DoAction(self, action);
}
