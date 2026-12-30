/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern GameWorld *gWorld;
extern s32 gState;
extern CPopupManager *gGame;

void Screen_PushCurrent(s32 a);
void Screen_PopCurrent(void);
void CControllerManager_SendMessage(void *p, s32 a, void *q, s32 b);
void State_SetFlag(s32 a, s32 b, s32 c);
void IInteractable_RemoveAction(u8 *o, s32 v);
void GPMenu_CCore_RefreshTarget(void *p, s32 v);

/* Rat suit: 0x35 puts it on and 0x36 takes it off (message 0x41 to the player with 1 or 0), updates flag 0x38 and
 * swaps the offered action. */
s32 CInteractableRatsuit_DoAction(u8 *self, s32 actionIndex) {
    u8 wearFlag[2];
    s32 slot;
    s32 moved;
    u8 *menu;
    u8 *entry;

    switch (self[actionIndex + 0x10]) {
        case 0x35:
            Screen_PushCurrent(0);
            wearFlag[0] = 1;
            CControllerManager_SendMessage(((u8 *) gWorld->player) + 0x128, 0x41, wearFlag, 2);
            Screen_PopCurrent();
            State_SetFlag(gState, 0x38, 1);
            IInteractable_RemoveAction(self, 0x35);
            slot = ((CInteractableRatsuit *) self)->actionCount;
            if (slot > ((CInteractableRatsuit *) self)->insertIndex) {
                do {
                    entry = self + (slot - 1);
                    moved = entry[0x10];
                    entry = self + slot;
                    slot -= 1;
                    entry[0x10] = moved;
                } while (slot > ((CInteractableRatsuit *) self)->insertIndex);
            }
            (self + ((CInteractableRatsuit *) self)->insertIndex)[0x10] = 0x36;
            ((CInteractableRatsuit *) self)->insertIndex                = ((CInteractableRatsuit *) self)->insertIndex + 1;
            ((CInteractableRatsuit *) self)->actionCount                = ((CInteractableRatsuit *) self)->actionCount + 1;
            entry                                                       = *(u8 **) (self + 4);
            *(s32 *) (entry + 4)                                        = *(s32 *) (entry + 4) & ~0x10000000;
            menu                                                        = (u8 *) gGame->menuBottom;
            if (menu != 0) {
                moved = *(s32 *) (menu + 4);
            } else {
                moved = 0x32;
            }
            if (moved == 0xc) {
                GPMenu_CCore_RefreshTarget(menu, (s32) ((CInteractableRatsuit *) self)->actor);
            }
            return 6;
        case 0x36:
            Screen_PushCurrent(0);
            wearFlag[1] = 0;
            CControllerManager_SendMessage(((u8 *) gWorld->player) + 0x128, 0x41, wearFlag + 1, 2);
            Screen_PopCurrent();
            State_SetFlag(gState, 0x38, 0);
            IInteractable_RemoveAction(self, 0x36);
            slot = ((CInteractableRatsuit *) self)->actionCount;
            if (slot > ((CInteractableRatsuit *) self)->insertIndex) {
                do {
                    entry = self + (slot - 1);
                    moved = entry[0x10];
                    entry = self + slot;
                    slot -= 1;
                    entry[0x10] = moved;
                } while (slot > ((CInteractableRatsuit *) self)->insertIndex);
            }
            entry                                        = self + ((CInteractableRatsuit *) self)->insertIndex;
            entry[0x10]                                  = 0x35;
            ((CInteractableRatsuit *) self)->insertIndex = ((CInteractableRatsuit *) self)->insertIndex + 1;
            ((CInteractableRatsuit *) self)->actionCount = ((CInteractableRatsuit *) self)->actionCount + 1;
            menu                                         = (u8 *) gGame->menuBottom;
            if (menu != 0) {
                moved = *(s32 *) (menu + 4);
            } else {
                moved = 0x32;
            }
            if (moved == 0xc) {
                GPMenu_CCore_RefreshTarget(menu, (s32) ((CInteractableRatsuit *) self)->actor);
            }
            return 6;
        default:
            return 0;
    }
}
