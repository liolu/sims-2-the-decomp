/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK State_SetInputLock(s32, M2C_UNK, M2C_UNK);
M2C_UNK CControllerManager_SendMessage(s32, M2C_UNK, s32, M2C_UNK);
extern GameWorld *gWorld;
extern s32 gScreen;

/* Brands the "Prime Heifer": locks the player controls and sends message 0xA to the object. */
s32 CInteractableCowthulu_DoAction(CInteractableCowthulu *self) {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    State_SetInputLock((s32) gWorld->player, 1, 0);
    CControllerManager_SendMessage((s32) self->actor + 0x128, 0xA, (s32) gWorld->player, 2);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    return 6;
}
