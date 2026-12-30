/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

extern "C" {
void CController_Ctor(void *a, void *b, void *c);
void ControllerParams_SetType(void *a, s32 b);
void ControllerParams_Ctor(void *a);

extern u8 CSocialController_vtable;

/* Constructor of the controller of a social meeting between two characters (type 0xD): no meeting object by
 * default. */
void *CSocialController_Ctor(u8 *self, u8 *owner) {
    u8 *params;
    CController_Ctor(self, owner, self + 0x18);
    params        = self + 0x18;
    *(u8 **) self = &CSocialController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0xD);
    *(s32 *) (params + 0x10) = 0;
    *(s32 *) (params + 0x14) = 0;
    *(s16 *) (self + 0x10)   = 0xD;
    ((VA *) self)->f3(*(s32 *) (owner + 4));
    return self;
}
}
