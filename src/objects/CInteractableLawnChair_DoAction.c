/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void CControllerManager_SendMessage(u8 *, s32, s32, s32);
extern void IInteractable_SaveActions(u8 *);
extern void IInteractable_RestoreActions(u8 *);
extern void IInteractable_RefreshHud(u8 *);
extern s32 CControllerManager_IsControllerActive(u8 *, s32, s32);
extern void CControllerManager_KillByType(u8 *, s32, s32);
extern s32 Game_ShowPopup(s32, s32, s32, s32, s32, s32);
extern u8 gScreen;
extern u8 gWorld;
extern u8 gGame;

/* Lawn chair: 0x64 "Sunbathe"installs the player (message 0xA), 0x0A"Stand Up" stops it. Popup 0xA1A if busy. */
s32 CInteractableLawnChair_DoAction(u8 *self, s32 action) {
    u8 *world;
    s32 insertPos;
    s32 slot;
    s32 moved;
    u8 *entry;

    if (self[action + 0x10] == 0x64) {
        if ((s32) ((CInteractableLawnChair *) self)->actor->user == 0) {
            if (*(s32 *) &gScreen == 0) {
                *(s32 *) &gScreen = 1;
            } else {
                *(s32 *) &gScreen = 0;
            }
            world                                      = *(u8 **) &gWorld;
            *(s32 *) (*(u8 **) (world + 0xF8) + 0x134) = (s32) ((CInteractableLawnChair *) self)->actor;
            *(s32 *) (*(u8 **) (self + 4) + 0x134)     = *(s32 *) (*(u8 **) &gWorld + 0xF8);
            CControllerManager_SendMessage(((u8 *) ((CInteractableLawnChair *) self)->actor) + 0x128, 0xA,
                                           (s32) (*(GameWorld **) &gWorld)->player, 2);
            if (*(s32 *) &gScreen == 0) {
                *(s32 *) &gScreen = 1;
            } else {
                *(s32 *) &gScreen = 0;
            }
            IInteractable_SaveActions(self);
            slot = ((CInteractableLawnChair *) self)->actionCount;
            if (slot > ((CInteractableLawnChair *) self)->insertIndex) {
                do {
                    entry = self + (slot - 1);
                    moved = entry[0x10];
                    entry = self + slot;
                    slot -= 1;
                    entry[0x10] = moved;
                } while (slot > ((CInteractableLawnChair *) self)->insertIndex);
            }
            insertPos                                      = ((CInteractableLawnChair *) self)->insertIndex;
            self[insertPos + 0x10]                         = 0xA;
            ((CInteractableLawnChair *) self)->insertIndex = ((CInteractableLawnChair *) self)->insertIndex + 1;
            ((CInteractableLawnChair *) self)->actionCount = ((CInteractableLawnChair *) self)->actionCount + 1;
            return 5;
        } else {
            Game_ShowPopup(*(s32 *) &gGame, 0xA1A, -1, 0, 0, 1);
            return 0;
        }
    }
    if (self[action + 0x10] == 0xA) {
        world = *(u8 **) &gWorld;
        if (CControllerManager_IsControllerActive(*(u8 **) (world + 0xF8) + 0xE0, 8, 0) == 0) {
            return 0;
        }
        if (*(s32 *) &gScreen == 0) {
            *(s32 *) &gScreen = 1;
        } else {
            *(s32 *) &gScreen = 0;
        }
        CControllerManager_KillByType(((u8 *) (*(GameWorld **) &gWorld)->player) + 0xE0, 8, 0);
        if (*(s32 *) &gScreen == 0) {
            *(s32 *) &gScreen = 1;
        } else {
            *(s32 *) &gScreen = 0;
        }
        IInteractable_RestoreActions(self);
        IInteractable_RefreshHud(self);
        return 6;
    }
    return 0;
}
