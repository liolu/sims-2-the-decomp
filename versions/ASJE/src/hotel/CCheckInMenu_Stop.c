/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_KillByType(s32, M2C_UNK, M2C_UNK);
M2C_UNK State_SetInputLock(s32, M2C_UNK, M2C_UNK);
M2C_UNK ActorList_DestroyAll(s32);
M2C_UNK Bg_ResetAllLayers();
s32 Game_GetPendingMenuId(s32, M2C_UNK);
extern s32 gGame;
extern GameWorld *gWorld;
extern s32 gScreen;
extern M2C_UNK gActorLists;

/* Closes the register: destroys the sprites, gives control back to the player unless menu 0x2C is about to open,
 * and releases the waiting guest. */
void CCheckInMenu_Stop(CCheckInMenu *self) {
    Bg_ResetAllLayers();
    ActorList_DestroyAll((gScreen * 0x34) + (s32) &gActorLists);
    if (Game_GetPendingMenuId(gGame, 1) != 0x2C) {
        State_SetInputLock((s32) gWorld->player, 0, 0);
    }
    if (self->viewOnly != 0) {
        return;
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    CControllerManager_KillByType((s32) self->guestActor + 0xE0, 8, 1);
    if (gScreen == 0) {
        gScreen = 1;
        return;
    }
    gScreen = 0;
}
