/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" void Screen_PushCurrent(s32);
extern "C" void Screen_PopCurrent(void);
extern "C" s32 CControllerManager_GetTopType(void *);
extern "C" void CControllerManager_KillByType(void *, s32, s32);
extern "C" void State_SetInputLock(void *, s32, s32);
extern "C" void *gWorld;

/* Closes the gift menu: releases the character and the player from waiting, gives control back and destroys the
 * frame, buttons and items. */
extern "C" void CGiveGiftMenu_Stop(void *self) {
    void *obj;
    s32 slot;
    s32 zero;

    Screen_PushCurrent(0);
    obj = (u8 *) ((u8 *) ((CGiveGiftMenu *) self)->recipient) + 0xE0;
    if (CControllerManager_GetTopType(obj) == 8) {
        CControllerManager_KillByType((u8 *) ((u8 *) ((CGiveGiftMenu *) self)->recipient) + 0xE0, 8, 0);
    }
    State_SetInputLock(*(void **) ((u8 *) gWorld + 0xF8), 0, 0);
    obj = (u8 *) *(void **) ((u8 *) gWorld + 0xF8) + 0xE0;
    if (CControllerManager_GetTopType(obj) == 8) {
        CControllerManager_KillByType((u8 *) *(void **) ((u8 *) gWorld + 0xF8) + 0xE0, 8, 0);
    }
    Screen_PopCurrent();
    obj = (void *) ((CGiveGiftMenu *) self)->frameSprite;
    if (obj != NULL) {
        if (obj != NULL) {
            ((VA *) obj)->f1();
        }
        *(void **) ((u8 *) self + 0x28) = NULL;
    }
    obj = (void *) ((CGiveGiftMenu *) self)->exitButton;
    if (obj != NULL) {
        if (obj != NULL) {
            ((VA *) obj)->f1();
        }
        *(void **) ((u8 *) self + 0x2C) = NULL;
    }
    obj = (void *) ((CGiveGiftMenu *) self)->giveButton;
    if (obj != NULL) {
        if (obj != NULL) {
            ((VA *) obj)->f1();
        }
        *(void **) ((u8 *) self + 0x30) = NULL;
    }
    slot = 0;
    zero = 0;
    do {
        obj = ((void **) ((u8 *) self + 0x34))[slot];
        if (obj != NULL) {
            if (obj != NULL) {
                ((VA *) obj)->f1();
            }
            ((void **) ((u8 *) self + 0x34))[slot] = (void *) zero;
        }
        slot += 1;
    } while (slot < 6);
}
