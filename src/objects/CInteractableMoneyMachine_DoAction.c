/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_SendMessage(s32, M2C_UNK, s32, M2C_UNK);
M2C_UNK GPMenu_CCore_RefreshTarget(s32, s32);
s32 IInteractable_DoAction();
M2C_UNK IInteractable_RemoveAction(void *, M2C_UNK);
extern CPopupManager *gGame;
extern GameWorld *gWorld;
extern s32 gScreen;

/* Money machine: 0x60 prints money, 0x61 processes the ingots in the pockets; the choice is sent with message 0xB
 * (0 or 1), then 0xA starts the machine. */
s32 CInteractableMoneyMachine_DoAction(CInteractableMoneyMachine *self, s32 action) {
    s32 menuBottom;
    u8 actionId;

    actionId = M2C_FIELD(((u8 *) self + action), u8 *, 0x10);
    switch (actionId) {                              /* irregular */
        case 0x60:
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            CControllerManager_SendMessage((s32) self->actor + 0x128, 0xB, 0, 2);
            CControllerManager_SendMessage((s32) self->actor + 0x128, 0xA, (s32) gWorld->player, 2);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            return 6;
        case 0x61:
            menuBottom = (s32) gGame->menuBottom;
            IInteractable_RemoveAction(self, 0x61);
            GPMenu_CCore_RefreshTarget(menuBottom, (s32) self->actor);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            CControllerManager_SendMessage((s32) self->actor + 0x128, 0xB, 1, 2);
            CControllerManager_SendMessage((s32) self->actor + 0x128, 0xA, (s32) gWorld->player, 2);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            return 6;
        default:
            return IInteractable_DoAction(self, action);
    }
}
