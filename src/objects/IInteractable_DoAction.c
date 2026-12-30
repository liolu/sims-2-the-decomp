/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_SendMessage(s32, M2C_UNK, s32, M2C_UNK);
extern GameWorld *gWorld;
extern s32 gScreen;

/* Default action: sends message 0xA to the object with the player as argument. Returns 3 for pick up (1), 6 for
 * action 0x0D, 0x2F or 0x30, else 2. */
s32 IInteractable_DoAction(IInteractable *self, s32 action) {
    u8 actionId;

    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    CControllerManager_SendMessage((s32) self->actor + 0x128, 0xA, (s32) gWorld->player, 2);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    actionId = M2C_FIELD(((u8 *) self + action), u8 *, 0x10);
    switch ((s32) actionId) {                        /* irregular */
        case 1:
            return 3;
        case 47:
        case 48:
        case 13:
            return 6;
        default:
            return 2;
    }
}
