/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(void *a);
};

extern "C" void CController_Ctor(void *a, void *b, void *c);
extern "C" void ControllerParams_SetType(void *a, s32 b);
extern "C" void ControllerParams_Ctor(void *a);
extern "C" s32 Sound_PlayAt(s32 a, void *b);
extern "C" u8 CCowthuluController_vtable;

/* Constructor of controller 60; for object 0x21 only, plays sound 0x13 at its position and keeps the handle at
 * +0x28. */
extern "C" void *CCowthuluController_Ctor(u8 *self, u8 *initData) {
    u8 *params;
    u8 *owner;

    CController_Ctor(self, initData, self + 0x18);
    params                                 = self + 0x18;
    ((CCowthuluController *) self)->vtable = (void *) &CCowthuluController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x3C);
    ((CCowthuluController *) self)->type      = 0x3C;
    ((CCowthuluController *) self)->loopSound = -1;
    ((VA *) self)->f3(*(void **) (initData + 4));
    owner = (u8 *) ((CCowthuluController *) self)->actor;
    if (((CActor *) owner)->id == 0x21) {
        ((CCowthuluController *) self)->loopSound = Sound_PlayAt(0x13, (u8 *) &((CActor *) owner)->pos.x);
    }
    return self;
}
