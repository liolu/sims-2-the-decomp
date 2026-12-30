/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK CBlurControllerParams_Ctor(void *);
extern M2C_UNK CBlurController_vtable;
}
struct VE {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the blur controller: type 69 (0x45), then copies the received parameters with SetParams. */
extern "C" void *CBlurController_Ctor(void *self, void *params) {
    CController_Ctor(self, params, (u8 *) self + 0x18);
    *(M2C_UNK **) self = (M2C_UNK *) &CBlurController_vtable;
    CBlurControllerParams_Ctor((u8 *) self + 0x18);
    *(s16 *) ((u8 *) self + 0x10) = 0x45;
    ((VE *) self)->f3(*(s32 *) ((u8 *) params + 4));
    return self;
}
