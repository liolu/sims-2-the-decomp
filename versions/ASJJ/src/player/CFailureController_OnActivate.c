/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CAnimationControllerParams_Ctor(void *);
M2C_UNK CAttachObjectControllerParams_Ctor(void *);
M2C_UNK CMessageControllerParams_Ctor(void *);
M2C_UNK ControllerParams_Dtor(void *);
M2C_UNK Actor_PushController(void *, s32, void *, s32);
M2C_UNK CControllerManager_SendMessage(void *, s32, void *, s32);
M2C_UNK CControllerManager_HasController(void *, s32, s32);
M2C_UNK CControllerManager_KillByType(void *, s32, s32);
M2C_UNK Game_OpenMenu(void *, s32, s32, s32, s32, s32);
M2C_UNK CFailureController_StartAbduction(void *);
M2C_UNK CFailureController_StartArrest(void *);
M2C_UNK CFailureController_StartGoonDefeat(void *);
M2C_UNK CFailureController_PlayFailureAnim(void *);
extern u8 data_0211df64;
extern u8 gWorld;
extern u8 gGame;

/* Starts failure +0x28 (0 to 9): closes the tools in use, locks the controls and picks abduction, grim cowboy,
 * arrest or defeat; +0x30 = probably the respawn. */
void CFailureController_OnActivate(CFailureController *self) {
    struct {
        u8 f8;
        u8 pad[3];
        u8 sA[0x3C];
        u8 sC[0x3C];
        u8 sD[0x24];
        u8 sE[0x1C];
    } F;
    u8 *hero;
    u8 *global;
    u8 *menu;
    s32 menuType;

    if (self->isRespawn != 0) {
        CAnimationControllerParams_Ctor(F.sA);
        *(volatile u16 *) (F.sA + 0x30) = ((u16 *) &data_0211df64)[self->cause];
        *(s32 *) (F.sA + 0x10)          = 0x266;
        if (*(volatile u16 *) (F.sA + 0x30) != 0x135) {
            Actor_PushController(self->actor, 3, F.sA, 0);
        }
        ControllerParams_Dtor(F.sA);
        self->finished = 1;
        return;
    }
    self->isFading = 0;
    F.f8           = 1;
    global         = *(u8 **) &gWorld;
    hero           = *(u8 **) (global + 0xF8);
    CControllerManager_SendMessage(hero + 0x128, 0x13, &F.f8, 2);
    if (CControllerManager_HasController(hero + 0xE0, 0x12, 0) != 0 ||
        CControllerManager_HasController(hero + 0xE0, 0x11, 0) != 0 ||
        CControllerManager_HasController(hero + 0xE0, 0x13, 0) != 0 ||
        CControllerManager_HasController(hero + 0xE0, 0x32, 0) != 0) {
        CControllerManager_KillByType(hero + 0xE0, 0x12, 0);
        CControllerManager_KillByType(hero + 0xE0, 0x11, 0);
        CControllerManager_KillByType(hero + 0xE0, 0x13, 0);
        CControllerManager_KillByType(hero + 0xE0, 0x32, 1);
        global = *(u8 **) &gGame;
        Game_OpenMenu(global, 0xC, 1, 1, self->cause, self->destination);
        self->finished = 1;
        return;
    }
    global = *(u8 **) &gGame;
    menu   = *(u8 **) (global + 0xDAC);
    if (menu != NULL) {
        menuType = *(s32 *) (menu + 4);
    } else {
        menuType = 0x32;
    }
    if (menuType == 0xC) {
        *(s32 *) (menu + 0x6C) = 2;
    }
    switch (self->cause) {
        case 0:
            CFailureController_StartAbduction(self);
            return;
        case 2:
        case 3:
        case 4:
        case 6:
        case 9:
            CAnimationControllerParams_Ctor(F.sC);
            CAttachObjectControllerParams_Ctor(F.sD);
            CMessageControllerParams_Ctor(F.sE);
            *(u16 *) (F.sE + 0x14)   = 0x4C;
            *(void **) (F.sE + 0x10) = self->actor;
            Actor_PushController(self->actor, 0x21, F.sE, 0);
            CFailureController_PlayFailureAnim(self);
            ControllerParams_Dtor(F.sE);
            ControllerParams_Dtor(F.sD);
            ControllerParams_Dtor(F.sC);
            return;
        case 1:
        case 5:
        case 7:
            CFailureController_StartArrest(self);
            return;
        case 8:
            CFailureController_StartGoonDefeat(self);
            return;
        default:
            return;
    }
}
