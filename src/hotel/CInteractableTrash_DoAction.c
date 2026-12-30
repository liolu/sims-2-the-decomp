/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_SendMessage(s32, M2C_UNK, s32, M2C_UNK);
extern GameWorld *gWorld;
extern s32 gScreen;

/* Debris of a broken object: the "Dispose" action sends message 0xA, which starts the cleanup. */
s32 CInteractableTrash_DoAction(CInteractableTrash *self) {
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
