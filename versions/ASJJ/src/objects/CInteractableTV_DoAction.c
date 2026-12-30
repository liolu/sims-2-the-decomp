/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CControllerManager_KillByType(s32, s32, s32);
void CControllerManager_SendMessage(void *, s32, s32, s32);
void *CListManager_GetHead(void *);
void *Mem_New(s32, s32, s32);
void *CInteractableTV_Ctor(void *, void *, u16);
void IInteractable_RemoveAction(void *, s32);
void Game_ShowPopup(s32, s32, s32, s32, s32, s32);
void IInteractable_SaveActions(void *);
void IInteractable_RestoreActions(void *);
s32 IInteractablePlaceable_DoAction(void *, s32);
extern s32 gGame;
extern void *gWorld;
extern s32 gScreen;
extern u8 gActorLists[];

/* Television: 0x22 turn on (message 0x4F, turns off the other TVs of the room), 0x23 turn off (0x50), 0x51 watch
 * (0x51), 0x5B next channel (0x59), 0x0C stop. */
s32 CInteractableTV_DoAction(void *self, s32 action) {
    u8 *bytes = (u8 *) self;
    void **node;
    u8 *otherTv;
    void *oldMenu;
    void *newMenu;
    s32 slot;
    s32 moved;
    u8 *entry;

    switch (*(u8 *) (bytes + action + 0x10)) {
        case 0x22:
            if ((s32) ((CInteractableTV *) bytes)->actor->user == 0) {
                ((CInteractableTV *) bytes)->isOn = 1;
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                (*(GameWorld **) &gWorld)->player->user  = ((CInteractableTV *) bytes)->actor;
                ((CInteractableTV *) bytes)->actor->user = (*(GameWorld **) &gWorld)->player;
                CControllerManager_SendMessage(((u8 *) ((CInteractableTV *) bytes)->actor) + 0x128, 0x4F,
                                               (s32) (*(GameWorld **) &gWorld)->player, 2);
                for (node = (void **) CListManager_GetHead(gActorLists + gScreen * 0x34); node != NULL;
                     node = (void **) node[1]) {
                    otherTv = (u8 *) node[0];
                    if (otherTv != *(u8 **) (bytes + 4) && *(u16 *) (otherTv + 0xC) == 0xB &&
                        *(u16 *) (otherTv + 0xA) == 0x68) {
                        CControllerManager_SendMessage(otherTv + 0x128, 0x53, (s32) (*(GameWorld **) &gWorld)->player, 2);
                        oldMenu = *(void **) (otherTv + 0x130);
                        if (oldMenu != NULL) {
                            if (oldMenu != NULL) {
                                (*(void (**)(void *))(*(u8 **) oldMenu + 4))(oldMenu);
                            }
                            newMenu = Mem_New(0x5C, 0, 4);
                            if (newMenu != NULL) {
                                newMenu = CInteractableTV_Ctor(newMenu, otherTv, *(u16 *) (otherTv + 0xA));
                            }
                            *(void **) (otherTv + 0x130) = newMenu;
                        }
                    }
                }
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                IInteractable_RemoveAction(self, 0x22);
                slot = ((CInteractableTV *) bytes)->actionCount;
                if (slot > 0) {
                    do {
                        entry = bytes + (slot - 1);
                        moved = entry[0x10];
                        entry = bytes + slot;
                        slot -= 1;
                        entry[0x10] = moved;
                    } while (slot > 0);
                }
                ((CInteractableTV *) bytes)->actions[0]  = 0x23;
                ((CInteractableTV *) bytes)->insertIndex = ((CInteractableTV *) bytes)->insertIndex + 1;
                ((CInteractableTV *) bytes)->actionCount = ((CInteractableTV *) bytes)->actionCount + 1;
                slot                                     = ((CInteractableTV *) bytes)->actionCount;
                if (slot > 0) {
                    do {
                        entry = bytes + (slot - 1);
                        moved = entry[0x10];
                        entry = bytes + slot;
                        slot -= 1;
                        entry[0x10] = moved;
                    } while (slot > 0);
                }
                ((CInteractableTV *) bytes)->actions[0]  = 0x51;
                ((CInteractableTV *) bytes)->insertIndex = ((CInteractableTV *) bytes)->insertIndex + 1;
                ((CInteractableTV *) bytes)->actionCount = ((CInteractableTV *) bytes)->actionCount + 1;
                return 4;
            }
            Game_ShowPopup(gGame, 0xA1A, -1, 0, 0, 1);
            return 0;
        case 0x23:
            if ((s32) ((CInteractableTV *) bytes)->actor->user == 0) {
                ((CInteractableTV *) bytes)->isOn = 0;
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                (*(GameWorld **) &gWorld)->player->user  = ((CInteractableTV *) bytes)->actor;
                ((CInteractableTV *) bytes)->actor->user = (*(GameWorld **) &gWorld)->player;
                CControllerManager_SendMessage(((u8 *) ((CInteractableTV *) bytes)->actor) + 0x128, 0x50,
                                               (s32) (*(GameWorld **) &gWorld)->player, 2);
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                IInteractable_RemoveAction(self, 0x23);
                IInteractable_RemoveAction(self, 0x51);
                slot = ((CInteractableTV *) bytes)->actionCount;
                if (slot > 0) {
                    do {
                        entry = bytes + (slot - 1);
                        moved = entry[0x10];
                        entry = bytes + slot;
                        slot -= 1;
                        entry[0x10] = moved;
                    } while (slot > 0);
                }
                ((CInteractableTV *) bytes)->actions[0]  = 0x22;
                ((CInteractableTV *) bytes)->insertIndex = ((CInteractableTV *) bytes)->insertIndex + 1;
                ((CInteractableTV *) bytes)->actionCount = ((CInteractableTV *) bytes)->actionCount + 1;
                return 4;
            }
            Game_ShowPopup(gGame, 0xA1A, -1, 0, 0, 1);
            return 0;
        case 0x51:
            if ((s32) ((CInteractableTV *) bytes)->actor->user == 0) {
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                (*(GameWorld **) &gWorld)->player->user  = ((CInteractableTV *) bytes)->actor;
                ((CInteractableTV *) bytes)->actor->user = (*(GameWorld **) &gWorld)->player;
                CControllerManager_SendMessage(((u8 *) ((CInteractableTV *) bytes)->actor) + 0x128, 0x51,
                                               (s32) (*(GameWorld **) &gWorld)->player, 2);
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                IInteractable_SaveActions(self);
                slot = ((CInteractableTV *) bytes)->actionCount;
                if (slot > ((CInteractableTV *) bytes)->insertIndex) {
                    do {
                        entry = bytes + (slot - 1);
                        moved = entry[0x10];
                        entry = bytes + slot;
                        slot -= 1;
                        entry[0x10] = moved;
                    } while (slot > ((CInteractableTV *) bytes)->insertIndex);
                }
                entry                                    = bytes + ((CInteractableTV *) bytes)->insertIndex;
                entry[0x10]                              = 0xC;
                ((CInteractableTV *) bytes)->insertIndex = ((CInteractableTV *) bytes)->insertIndex + 1;
                ((CInteractableTV *) bytes)->actionCount = ((CInteractableTV *) bytes)->actionCount + 1;
                slot                                     = ((CInteractableTV *) bytes)->actionCount;
                if (slot > ((CInteractableTV *) bytes)->insertIndex) {
                    do {
                        entry = bytes + (slot - 1);
                        moved = entry[0x10];
                        entry = bytes + slot;
                        slot -= 1;
                        entry[0x10] = moved;
                    } while (slot > ((CInteractableTV *) bytes)->insertIndex);
                }
                entry                                    = bytes + ((CInteractableTV *) bytes)->insertIndex;
                entry[0x10]                              = 0x5B;
                ((CInteractableTV *) bytes)->insertIndex = ((CInteractableTV *) bytes)->insertIndex + 1;
                ((CInteractableTV *) bytes)->actionCount = ((CInteractableTV *) bytes)->actionCount + 1;
                return 5;
            }
            Game_ShowPopup(gGame, 0xA1A, -1, 0, 0, 1);
            return 0;
        case 0x5B:
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            CControllerManager_SendMessage(((u8 *) ((CInteractableTV *) bytes)->actor) + 0x128, 0x59,
                                           (s32) (*(GameWorld **) &gWorld)->player, 2);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            return 5;
        case 0xC:
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            CControllerManager_KillByType((s32) (*(GameWorld **) &gWorld)->player + 0xE0, 8, 0);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            IInteractable_RestoreActions(self);
            return 4;
        default:
            return IInteractablePlaceable_DoAction(self, action);
    }
}
