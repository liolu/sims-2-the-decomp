/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_SendMessage(s32, M2C_UNK, s32, M2C_UNK);
s32 IInteractablePlaceable_DoAction();
extern GameWorld *gWorld;
extern s32 gScreen;

/* Pet Bunyip: action 0x19 "Feed" sends message 0xA to the animal; the rest follows the furniture actions. */
s32 CInteractableBunyip_DoAction(CInteractableBunyip *self, s32 action) {
    if (M2C_FIELD(((u8 *) self + action), u8 *, 0x10) == 0x19) {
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
        return 6;
    }
    return IInteractablePlaceable_DoAction(self, action);
}
