/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_KillByType(s32, M2C_UNK, M2C_UNK);
s32 CControllerManager_IsControllerActive(s32, M2C_UNK, M2C_UNK);
M2C_UNK CControllerManager_SendMessage(void *, M2C_UNK, s32, M2C_UNK);
M2C_UNK Game_ShowPopup(s32, s32, M2C_UNK, s32, s32, s32);
M2C_UNK IInteractable_RefreshHud(void *);
M2C_UNK IInteractable_RestoreActions(void *);
M2C_UNK IInteractable_SaveActions(void *);
s32 IInteractablePlaceable_DoAction();
extern s32 gGame;
extern GameWorld *gWorld;
extern s32 gScreen;

/* Treadmill: 0x21 "Run"starts (message 0xA), 0x0C"Stop" stops and restores the actions. Popup 0xA1A if busy. */
s32 CInteractableTreadmill_DoAction(void *self, s32 action) {
    u8 *bytes = (u8 *) self;
    s32 slot;
    s32 moved;
    u8 *entry;
    s32 result;

    switch (*(u8 *) (bytes + action + 0x10)) {
        case 0x21:
            if ((s32) ((CInteractableTreadmill *) bytes)->actor->user == 0) {
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                CControllerManager_SendMessage(((u8 *) ((CInteractableTreadmill *) bytes)->actor) + 0x128, 0xA,
                                               (s32) gWorld->player, 2);
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                IInteractable_SaveActions(self);
                slot = ((CInteractableTreadmill *) bytes)->actionCount;
                if (slot > ((CInteractableTreadmill *) bytes)->insertIndex) {
                    do {
                        entry = bytes + (slot - 1);
                        moved = entry[0x10];
                        entry = bytes + slot;
                        slot -= 1;
                        entry[0x10] = moved;
                    } while (slot > ((CInteractableTreadmill *) bytes)->insertIndex);
                }
                entry                                           = bytes + ((CInteractableTreadmill *) bytes)->insertIndex;
                entry[0x10]                                     = 0xC;
                ((CInteractableTreadmill *) bytes)->insertIndex = ((CInteractableTreadmill *) bytes)->insertIndex + 1;
                ((CInteractableTreadmill *) bytes)->actionCount = ((CInteractableTreadmill *) bytes)->actionCount + 1;
                result                                          = 5;
            } else {
                Game_ShowPopup(gGame, 0xA1A, -1, 0, 0, 1);
                result = 0;
            }
            break;
        case 0xC:
            if (CControllerManager_IsControllerActive((s32) gWorld->player + 0xE0, 8, 0) == 0) {
                result = 0;
                break;
            }
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            CControllerManager_KillByType((s32) gWorld->player + 0xE0, 8, 0);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            IInteractable_RestoreActions(self);
            IInteractable_RefreshHud(self);
            result = 6;
            break;
        default:
            result = IInteractablePlaceable_DoAction(self, action);
            break;
    }
    return result;
}
