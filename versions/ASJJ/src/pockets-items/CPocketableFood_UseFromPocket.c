/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Pocket_RemoveItemAt(u8 *, s32);
M2C_UNK CAnimationControllerParams_Ctor(u8 *);
M2C_UNK CAttachObjectControllerParams_Ctor(u8 *);
M2C_UNK CWaitForControllerParams_Ctor(u8 *);
M2C_UNK CMessageControllerParams_Ctor(u8 *);
M2C_UNK CCoreStateControllerParams_Ctor(u8 *);
M2C_UNK CSFXControllerParams_Ctor(u8 *);
M2C_UNK Actor_PushController(u8 *, s32, u8 *, s32);
M2C_UNK ControllerParams_Dtor(u8 *);
M2C_UNK Sanity_ClearUrge(u8 *, s32);
M2C_UNK GPMenu_CCore_RefreshPockets(u8 *);

extern u8 gState;
extern u8 gScreen;
extern u8 gWorld;
extern CPopupManager *gGame;

/* Consumes the chosen food: removes it from the pockets, plays the eating (+0xE = 1) or drinking (+0xE = 0)
 * animation and closes the pocket list. */
void CPocketableFood_UseFromPocket(u8 *self) {
    u8 paramsBuffer[0x118];
    u8 *hero;
    u8 *menu;
    s32 menuType;
    u32 tmp;
    u8 *world;
    u8 *openMenu;
    u8 *heroPos;

    {
        s32 un;
        Pocket_RemoveItemAt(*(u8 **) &gState + 0x18, un);
    }

    if (*(u32 *) &gScreen == 0) {
        *(u32 *) &gScreen = 1;
    } else {
        *(u32 *) &gScreen = 0;
    }

    CAnimationControllerParams_Ctor(paramsBuffer + 0xc);
    CAttachObjectControllerParams_Ctor(paramsBuffer + 0x48);
    CWaitForControllerParams_Ctor(paramsBuffer + 0xcc);
    CMessageControllerParams_Ctor(paramsBuffer + 0x6c);
    CCoreStateControllerParams_Ctor(paramsBuffer + 0x88);
    CSFXControllerParams_Ctor(paramsBuffer + 0xa4);

    ((CCoreStateControllerParams *) (paramsBuffer + 0x88))->menuState = 0;
    hero                                                              = *(u8 **) (*(u8 **) &gWorld + 0xf8);
    Actor_PushController(hero, 0x26, paramsBuffer + 0x88, 0);

    menu = (u8 *) gGame->menuBottom;
    if (menu != NULL) {
        menuType = *(s32 *) (menu + 4);
    } else {
        menuType = 0x32;
    }
    if (menuType == 0xc) {
        *(s32 *) (menu + 0x6c) = 2;
    }

    if (self[0xe] != 0) {
        ((CAttachObjectControllerParams *) (paramsBuffer + 0x48))->unk_10 = 0x14b;
        ((CAttachObjectControllerParams *) (paramsBuffer + 0x48))->unk_12 = 0x14b;
        hero                                                              = *(u8 **) (*(u8 **) &gWorld + 0xf8);
        Actor_PushController(hero, 0x22, paramsBuffer + 0x48, 0);

        ((CAnimationControllerParams *) (paramsBuffer + 0xC))->animId = 0x11;
        hero                                                          = *(u8 **) (*(u8 **) &gWorld + 0xf8);
        Actor_PushController(hero, 3, paramsBuffer + 0xc, 0);

        ((CSFXControllerParams *) (paramsBuffer + 0xA4))->soundId   = 0x2a0;
        world                                                       = *(u8 **) &gWorld;
        ((CSFXControllerParams *) (paramsBuffer + 0xA4))->handlePtr = *(u8 **) (world + 0xf8) + 0x144;
        Actor_PushController(*(u8 **) (world + 0xf8), 0x2d, paramsBuffer + 0xa4, 0);

        ((CWaitForControllerParams *) (paramsBuffer + 0xCC))->urgeToClear = 1;
        ((CWaitForControllerParams *) (paramsBuffer + 0xCC))->unk_24      = 1;
        ((CWaitForControllerParams *) (paramsBuffer + 0xCC))->duration    = 0x3c;
        ((CWaitForControllerParams *) (paramsBuffer + 0xCC))->waitAnim    = 0x10;
        ((CWaitForControllerParams *) (paramsBuffer + 0xCC))->unk_28      = 2;
        ((CWaitForControllerParams *) (paramsBuffer + 0xCC))->exitKeys    = 0;
        hero                                                              = *(u8 **) (*(u8 **) &gWorld + 0xf8);
        Actor_PushController(hero, 8, paramsBuffer + 0xcc, 0);

        world                                                     = *(u8 **) &gWorld;
        hero                                                      = *(u8 **) (world + 0xf8);
        heroPos                                                   = hero + 0x78;
        tmp                                                       = *(u32 *) (hero + 0x78);
        *(u32 *) (paramsBuffer + 0)                               = tmp;
        ((CSFXControllerParams *) (paramsBuffer + 0xA4))->posX    = tmp;
        tmp                                                       = *(u32 *) (heroPos + 4);
        *(u32 *) (paramsBuffer + 4)                               = tmp;
        ((CSFXControllerParams *) (paramsBuffer + 0xA4))->posY    = tmp;
        tmp                                                       = *(u32 *) (heroPos + 8);
        ((CSFXControllerParams *) (paramsBuffer + 0xA4))->soundId = 1;
        *(u32 *) (paramsBuffer + 8)                               = tmp;
        ((CSFXControllerParams *) (paramsBuffer + 0xA4))->posZ    = tmp;
        Actor_PushController(*(u8 **) (world + 0xf8), 0x2d, paramsBuffer + 0xa4, 0);

        ((CAnimationControllerParams *) (paramsBuffer + 0xC))->animId = 0xf;
        hero                                                          = *(u8 **) (*(u8 **) &gWorld + 0xf8);
        Actor_PushController(hero, 3, paramsBuffer + 0xc, 0);

        ((CAttachObjectControllerParams *) (paramsBuffer + 0x48))->unk_10 = 0x108;
        ((CAttachObjectControllerParams *) (paramsBuffer + 0x48))->unk_12 = 0x107;
        hero                                                              = *(u8 **) (*(u8 **) &gWorld + 0xf8);
        Actor_PushController(hero, 0x22, paramsBuffer + 0x48, 0);
    } else {
        Sanity_ClearUrge(*(u8 **) &gState + 0x216C, 0);

        ((CAnimationControllerParams *) (paramsBuffer + 0xC))->animId         = 0x53;
        ((CAnimationControllerParams *) (paramsBuffer + 0xC))->unk_28         = 2;
        ((CAnimationControllerParams *) (paramsBuffer + 0xC))->sendEndMessage = 0;
        ((CAnimationControllerParams *) (paramsBuffer + 0xC))->unk_24         = 0;
        hero                                                                  = *(u8 **) (*(u8 **) &gWorld + 0xf8);
        Actor_PushController(hero, 3, paramsBuffer + 0xc, 0);

        ((CAttachObjectControllerParams *) (paramsBuffer + 0x48))->unk_10 = 0x106;
        hero                                                              = *(u8 **) (*(u8 **) &gWorld + 0xf8);
        Actor_PushController(hero, 0x22, paramsBuffer + 0x48, 0);
    }

    if (*(u32 *) &gScreen == 0) {
        *(u32 *) &gScreen = 1;
    } else {
        *(u32 *) &gScreen = 0;
    }

    openMenu = (u8 *) gGame->menuBottom;
    if (openMenu != NULL) {
        tmp = *(u32 *) (openMenu + 4);
    } else {
        tmp = 0x32;
    }
    if (tmp == 0xc) {
        GPMenu_CCore_RefreshPockets(openMenu);
    }

    ControllerParams_Dtor(paramsBuffer + 0xa4);
    ControllerParams_Dtor(paramsBuffer + 0x88);
    ControllerParams_Dtor(paramsBuffer + 0x6c);
    ControllerParams_Dtor(paramsBuffer + 0xcc);
    ControllerParams_Dtor(paramsBuffer + 0x48);
    ControllerParams_Dtor(paramsBuffer + 0xc);
}
