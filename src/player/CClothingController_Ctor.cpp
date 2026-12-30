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
extern u8 CClothingController_vtable;

/* Constructs controller 61 (outfit change): by default outfit 0, effect on (+0x30 = 1), change not forced (+0x31 =
 * 0). */
extern "C" void *CClothingController_Ctor(void *arg0, void *createInfo) {
    void *self;
    void *a1;
    void *params;
    self = arg0;
    a1   = createInfo;
    CController_Ctor(self, (s32) a1, (u8 *) self + 0x18);
    params          = (u8 *) self + 0x18;
    *(void **) self = &CClothingController_vtable;
    ControllerParams_Ctor(params, &CClothingController_vtable);
    ControllerParams_SetType(params, 0x3d);
    *(s32 *) ((u8 *) params + 0x10) = 0;
    *(s32 *) ((u8 *) params + 0x14) = -1;
    *(s8 *) ((u8 *) params + 0x18)  = 1;
    *(s8 *) ((u8 *) params + 0x19)  = 0;
    *(u16 *) ((u8 *) self + 0x10)   = 0x3d;
    ((VA *) self)->f3(*(s32 *) ((u8 *) a1 + 4));

    return self;
}
