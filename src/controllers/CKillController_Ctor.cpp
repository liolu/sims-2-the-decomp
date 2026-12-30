/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};
extern "C" {
extern u8 CKillController_vtable;
void CController_Ctor(...);
void ControllerParams_SetType(...);
void ControllerParams_Ctor(...);

/* Constructor of the controller that removes an actor (type 0x1E): by default removes its own actor without
 * touching the room table. */
void *CKillController_Ctor(void *self, void *arg1) {
    u8 *obj;
    u8 *params;
    obj = (u8 *) self;
    CController_Ctor(self, arg1, obj + 0x18);
    params       = obj + 0x18;
    *(u8 **) obj = &CKillController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x1E);
    *(s32 *) (params + 0x10) = 0;
    *(u8 *) (params + 0x14)  = 0;
    *(s16 *) (obj + 0x10)    = 0x1E;
    ((VA *) obj)->f3(*(s32 *) ((u8 *) arg1 + 4));
    return self;
}
}
