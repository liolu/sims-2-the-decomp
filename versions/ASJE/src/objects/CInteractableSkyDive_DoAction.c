/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 *gWorld;
extern s32 gScreen;

s32 CControllerManager_GetTopType(u8 *);
void CControllerManager_SendMessage(u8 *, s32, s32, s32);
void IInteractable_SaveActions(u8 *);
s32 CControllerManager_IsControllerActive(u8 *, s32, s32);
void IInteractable_RestoreActions(u8 *);
void IInteractable_RefreshHud(u8 *);
s32 IInteractableMonthly_DoAction(u8 *, s32);

/* Sky diving machine: 0x32 "Freefall"starts and 0x33"Land" ends, both through message 0xA; the actions are saved
 * during use. */
s32 CInteractableSkyDive_DoAction(u8 *self, s32 actionIndex) {
    s32 slot;
    s32 actionId;
    u8 *entry;

    actionId = (self + actionIndex)[0x10];
    if (actionId == 0x32) {
        if (CControllerManager_GetTopType(((u8 *) ((GameWorld *) gWorld)->player) + 0xe0) != 7) {
            return 0;
        }
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        CControllerManager_SendMessage(((u8 *) ((CInteractableSkyDive *) self)->actor) + 0x128, 0xa,
                                       (s32) ((GameWorld *) gWorld)->player, 2);
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        IInteractable_SaveActions(self);
        slot = ((CInteractableSkyDive *) self)->actionCount;
        if (slot > ((CInteractableSkyDive *) self)->insertIndex) {
            do {
                entry    = self + (slot - 1);
                actionId = entry[0x10];
                entry    = self + slot;
                slot -= 1;
                entry[0x10] = actionId;
            } while (slot > ((CInteractableSkyDive *) self)->insertIndex);
        }
        entry                                        = self + ((CInteractableSkyDive *) self)->insertIndex;
        entry[0x10]                                  = 0x33;
        ((CInteractableSkyDive *) self)->insertIndex = ((CInteractableSkyDive *) self)->insertIndex + 1;
        ((CInteractableSkyDive *) self)->actionCount = ((CInteractableSkyDive *) self)->actionCount + 1;
        return 5;
    }
    if (actionId == 0x33) {
        if (CControllerManager_IsControllerActive(((u8 *) ((GameWorld *) gWorld)->player) + 0xe0, 8, 0) == 0) {
            return 0;
        }
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        CControllerManager_SendMessage(((u8 *) ((CInteractableSkyDive *) self)->actor) + 0x128, 0xa,
                                       (s32) ((GameWorld *) gWorld)->player, 2);
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        IInteractable_RestoreActions(self);
        IInteractable_RefreshHud(self);
        return 6;
    }
    return IInteractableMonthly_DoAction(self, actionIndex);
}
