/* compiler: 1.2/sp2p3 */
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
extern "C" u8 CAttachedObjAnimController_vtable;

/* Constructor of the controller that animates the objects held by an actor (type 0x23): targets both hands with
 * animation 0, without waiting for the end. */
extern "C" void *CAttachedObjAnimController_Ctor(u8 *self, u8 *initParams) {
    u8 *params;

    CController_Ctor(self, initParams, self + 0x18);
    params          = self + 0x18;
    *(void **) self = (void *) &CAttachedObjAnimController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x23);
    *(s8 *) (params + 0x10)  = 2;
    *(s16 *) (params + 0x12) = 0;
    *(s8 *) (params + 0x14)  = 0;
    *(s8 *) (params + 0x15)  = 1;
    *(s8 *) (params + 0x16)  = 0;
    *(s16 *) (self + 0x10)   = 0x23;
    ((VA *) self)->f3(*(void **) (initParams + 4));
    *(s8 *) (self + 0x30) = 0;
    return self;
}
