/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

s32 CControllerManager_GetTopType(s32);
M2C_UNK GPMenu_CTabInteract_HandleActionResult(void *, s32, u16);
M2C_UNK Sound_Play(s32);
extern CPopupManager *gGame;
extern GameWorld *gWorld;

/* Click on an action: refused if disabled or if the player is busy, plays sound 0x159, calls DoAction of the
 * target and handles the result. */
void GPMenu_CInteractSelector_OnClick(GPMenu_CInteractSelector *self) {
    s32 topType;
    u16 actionIndex;
    void **target;
    void *tab;

    if ((self->flags & 1) != 1) {
        return;
    }
    if (M2C_FIELD(self, u8 *, 0x94) != 0) {
        return;
    }
    tab = (void *) self->scale.x;
    if (M2C_FIELD(M2C_FIELD(tab, void **, 0xC), s32 *, 0x6C) == 2) {
        return;
    }
    if (M2C_FIELD(gGame, s32 *, 0xDF0) != 0x32) {
        return;
    }
    if (M2C_FIELD(gGame, s32 *, 0xE10) != 0x32) {
        return;
    }
    actionIndex = self->id;
    topType     = CControllerManager_GetTopType((s32) gWorld->player + 0xE0);
    if (topType == 3) {
        return;
    }
    if (topType == 0x10) {
        return;
    }
    Sound_Play(0x159);
    target = M2C_FIELD(*M2C_FIELD(tab, void ***, 0x300), void ***, 0x130);
    GPMenu_CTabInteract_HandleActionResult(tab, M2C_FIELD(*target, s32(**)(void **, u16), 0x14)(target, actionIndex),
                                           actionIndex);
}
