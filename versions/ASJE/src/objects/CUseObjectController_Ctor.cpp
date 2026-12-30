/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};
extern "C" void CController_Ctor(void *, s32, void *);
extern "C" void CUseObjectControllerParams_Ctor(void *, void *);
extern u8 CUseObjectController_vtable;

/* Constructs controller 20 (object use): default parameters, no sound playing (+0x8C = -1), then copies the
 * received parameters. */
extern "C" void *CUseObjectController_Ctor(void *arg0, void *createInfo) {
    void *self;
    void *a1;
    void *sub;
    self = arg0;
    a1   = createInfo;
    CController_Ctor(self, (s32) a1, (u8 *) self + 0x18);
    *(void **) self = &CUseObjectController_vtable;
    CUseObjectControllerParams_Ctor((u8 *) self + 0x18, &CUseObjectController_vtable);
    *(s32 *) ((u8 *) self + 0x70) = 0;
    *(s32 *) ((u8 *) self + 0x74) = 0;
    *(s32 *) ((u8 *) self + 0x78) = 0;
    *(s32 *) ((u8 *) self + 0x7c) = 0;
    *(s32 *) ((u8 *) self + 0x80) = 0;
    *(s32 *) ((u8 *) self + 0x84) = 0;
    *(u16 *) ((u8 *) self + 0x10) = 0x14;
    ((VA *) self)->f3(*(s32 *) ((u8 *) a1 + 4));
    *(s32 *) ((u8 *) self + 0x8c) = -1;
    return self;
}
