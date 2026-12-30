/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VObj02036424 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32);
};
extern "C" void CController_Ctor(void *, void *, void *);
extern "C" void ControllerParams_Ctor(void *);
extern "C" void ControllerParams_SetType(void *, s32);
extern u8 CCrimeController_vtable[];

/* Constructor of controller 50: controls free (+0x2D), no aiming (+0x2E), camera-relative movement (+0x2F), 4
 * empty targets from +0x34. */
extern "C" u8 *CCrimeController_Ctor(u8 *self, u8 *params) {
    u8 *paramBlock;
    CController_Ctor(self, params, self + 0x18);
    paramBlock      = self + 0x18;
    *(void **) self = CCrimeController_vtable;
    ControllerParams_Ctor(paramBlock);
    ControllerParams_SetType(paramBlock, 0x32);
    *(s32 *) (paramBlock + 0x10) = 0;
    *(u16 *) (self + 0x10)       = 0x32;
    ((VObj02036424 *) self)->f3(*(s32 *) (params + 4));
    self[0x2D] = 0;
    self[0x2F] = 1;
    self[0x2E] = 0;
    {
        u8 i;
        for (i = 0; i < 4; i++) {
            *(s32 *) (self + 0x34 + i * 8) = 0;
            *(u16 *) (self + 0x38 + i * 8) = 0;
        }
    }
    return self;
}
