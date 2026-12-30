/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" void CController_Ctor(void *, void *, void *);
extern "C" void ControllerParams_SetType(void *, s32);
extern "C" void ControllerParams_Ctor(void *);
extern "C" u8 CAttachObjectController_vtable;

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 b);
};

/* Constructor of the controller that puts objects in an actor's hands (type 0x22): no object (0x14B) or animation
 * (0x135); the holder is its own actor by default. */
extern "C" void *CAttachObjectController_Ctor(void *self, void *initParams) {
    s32 i;
    s32 z;
    u8 *params;
    u8 *bytes = (u8 *) self;

    CController_Ctor(self, initParams, bytes + 0x18);
    params          = bytes + 0x18;
    *(void **) self = (void *) &CAttachObjectController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x22);
    i = 0;
    z = i;
    do {
        ((u16 *) (params + 0x10))[i] = 0x14B;
        ((s32 *) (params + 0x14))[i] = z;
        i += 1;
    } while (i < 2);
    *(s16 *) (params + 0x1C) = 0x135;
    *(s8 *) (params + 0x1E)  = z;
    *(s32 *) (params + 0x20) = z;
    *(s16 *) (bytes + 0x10)  = 0x22;
    ((VA *) self)->f3(*(s32 *) ((u8 *) initParams + 4));
    if (*(s32 *) (bytes + 0x38) == 0) {
        *(s32 *) (bytes + 0x38) = *(s32 *) (bytes + 4);
    }
    return self;
}
