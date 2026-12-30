/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK State_SetInputLock(s32, M2C_UNK, M2C_UNK);
M2C_UNK CControllerManager_SendMessage(s32, M2C_UNK, s32, M2C_UNK);
s32 IInteractableMonthly_DoAction();
extern GameWorld *gWorld;
extern s32 gScreen;

/* "Mod Bed": the use action (0) unlocks the player controls and sends message 0xA; the rest follows the buyable
 * furniture. */
s32 CInteractableModBed_DoAction(CInteractableModBed *self, s32 action) {
    if (M2C_FIELD(((u8 *) self + action), u8 *, 0x10) == 0) {
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        State_SetInputLock((s32) gWorld->player, 0, 0);
        CControllerManager_SendMessage((s32) self->actor + 0x128, 0xA, (s32) gWorld->player, 2);
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        return 6;
    }
    return IInteractableMonthly_DoAction(self, action);
}
