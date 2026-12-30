/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern "C" void *gGame;
extern "C" s32 gScreen;
extern "C" void *gStylus;
extern "C" void *gState;
extern "C" void CActorSprite_Update(void *p);

struct W {
    s32 v;
};

struct VO02017454 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
};

struct VA02017454 {
    virtual void f0();
    virtual void f1();
    virtual s32 f2(void *p, W a, W b);
};

/* Follows the stylus and calls the reactions according to state +0x88 (0 idle, 1 held, 2 out); blocked if a menu
 * is pending or controls are locked. */
extern "C" void IActorStylus_Update(u8 *self) {
    volatile s32 sp[6];
    u8 *popup;
    u8 *stylus;
    u8 *state;
    s32 x;
    s32 y;
    s32 isInside;
    s32 touchState;
    s32 stateFlags;
    s32 menuId;

    popup = (u8 *) gGame;
    if (*(s32 *) (popup + (gScreen << 5) + 0xdf0) != 0x32) {
        return;
    }
    stylus = (u8 *) gStylus;
    if ((((u32) (((StylusState *) stylus)->touching << 29)) >> 31) != 0) {
        x                              = (s32) (((StylusState *) stylus)->x << 12);
        sp[0]                          = x;
        sp[2]                          = x;
        ((IActorStylus *) self)->pos.z = x;
        y                              = (s32) (*(u16 *) ((u8 *) gStylus + 0x2c) << 12);
        sp[1]                          = y;
        sp[3]                          = y;
        ((IActorStylus *) self)->rot.x = y;
        touchState                     = ((IActorStylus *) self)->rot.y;
        switch (touchState) {
            case 1:
                ((VO02017454 *) self)->f6();
                break;
            case 0:
                isInside = ((VA02017454 *) (u8 *) ((IActorStylus *) self)->touchRegion)
                               ->f2(self, *(W *) &((IActorStylus *) self)->pos.z, *(W *) &((IActorStylus *) self)->rot.x);
                if (isInside == 0) {
                    ((IActorStylus *) self)->rot.y = 2;
                } else {
                    x                              = ((IActorStylus *) self)->pos.z;
                    sp[4]                          = x;
                    ((IActorStylus *) self)->pos.x = x;
                    y                              = ((IActorStylus *) self)->rot.x;
                    sp[5]                          = y;
                    ((IActorStylus *) self)->pos.y = y;
                    ((VO02017454 *) self)->f5();
                    ((IActorStylus *) self)->rot.y = 1;
                }
                break;
            case 2:
                break;
        }
        goto done;
    }
    if (*(s32 *) ((CPopupManager *) popup)->requestTop != 0x32) {
        goto done;
    }
    if (*(s32 *) ((CPopupManager *) popup)->requestBottom != 0x32) {
        goto done;
    }
    state      = (u8 *) gState;
    stateFlags = *(s32 *) state;
    if ((stateFlags & 0x40) == 0 && (stateFlags & 0x80) == 0) {
        goto L20b4;
    }
    menuId = *(s32 *) (*(u8 *volatile *) &gGame + 0xdac);
    if (menuId != 0) {
        menuId = *(s32 *) ((u8 *) menuId + 4);
    } else {
        menuId = 0x32;
    }
    if (menuId == 0xc) {
        goto done;
    }
L20b4:
    touchState = ((IActorStylus *) self)->rot.y;
    if (touchState == 1) {
        ((VO02017454 *) self)->f7();
        isInside = ((VA02017454 *) (u8 *) ((IActorStylus *) self)->touchRegion)
                       ->f2(self, *(W *) &((IActorStylus *) self)->pos.z, *(W *) &((IActorStylus *) self)->rot.x);
        if (isInside != 0) {
            self[0x8c] = 1;
            ((VO02017454 *) self)->f8();
        }
    }
    ((IActorStylus *) self)->rot.y = 0;
done:
    CActorSprite_Update(self);
}
