/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

extern "C" {
void CController_Ctor(...);
void ControllerParams_SetType(...);
void ControllerParams_Ctor(...);
extern u8 CActorFlagController_vtable;

/* Constructor of the controller that changes an actor's flags (type 0x36): by default sets an empty mask on its
 * own actor. */
void *CActorFlagController_Ctor(void *arg0, void *initParams) {
    u8 *self = (u8 *) arg0;
    u8 *params;
    CController_Ctor(self, initParams, self + 0x18);
    params        = self + 0x18;
    *(u8 **) self = &CActorFlagController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x36);
    *(s32 *) (params + 0x10) = 0;
    *(s32 *) (params + 0x14) = 0;
    *(s8 *) (params + 0x18)  = 1;
    *(s16 *) (self + 0x10)   = 0x36;
    ((VA *) self)->f3(*(s32 *) ((u8 *) initParams + 4));
    return self;
}
}
