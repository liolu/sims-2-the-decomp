/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};
extern "C" void CController_Ctor(void *, s32, void *);
extern "C" void ControllerParams_Ctor(void *, void *);
extern "C" void ControllerParams_SetType(void *, s32);
extern "C" s32 Interactable_Create(s32, s32);
extern u8 CPocketableObjectController_vtable;

/* Constructs controller 21: creates with Interactable_Create the interaction of object +0x28 and keeps it at
 * +0x2C. */
extern "C" void *CPocketableObjectController_Ctor(void *arg0, void *createInfo) {
    void *self;
    void *a1;
    void *params;
    self = arg0;
    a1   = createInfo;
    CController_Ctor(self, (s32) a1, (u8 *) self + 0x18);
    params          = (u8 *) self + 0x18;
    *(void **) self = &CPocketableObjectController_vtable;
    ControllerParams_Ctor(params, &CPocketableObjectController_vtable);
    ControllerParams_SetType(params, 0x15);
    *(s32 *) ((u8 *) params + 0x10) = 0;
    *(s32 *) ((u8 *) self + 0x30)   = 0;
    *(s8 *) ((u8 *) self + 0x34)    = 0;
    *(u16 *) ((u8 *) self + 0x10)   = 0x15;
    ((VA *) self)->f3(*(s32 *) ((u8 *) a1 + 4));
    *(s32 *) ((u8 *) self + 0x2c) = Interactable_Create(*(s32 *) ((u8 *) self + 0x28), 0);
    return self;
}
