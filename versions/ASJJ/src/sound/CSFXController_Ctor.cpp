/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};
extern "C" void CController_Ctor(void *, void *, void *);
extern "C" void ControllerParams_Ctor(void *);
extern "C" void ControllerParams_SetType(void *, s32);
extern "C" u8 CSFXController_vtable;
extern "C" s32 data_02138ee8;

/* Constructor of the controller that plays a sound or music (type 0x2D): music 0x2A and sound 0x2A0 = none, no
 * position and no jingle. */
extern "C" void *CSFXController_Ctor(u8 *self, u8 *arg1) {
    volatile s32 sp[2];
    u8 *paramsPtr;
    s32 *noPosition;
    s32 s;
    CController_Ctor(self, arg1, self + 0x18);
    *(void **) self = &CSFXController_vtable;
    paramsPtr       = self + 0x18;
    ControllerParams_Ctor(paramsPtr);
    *(s32 *) (paramsPtr + 0x18) = 0;
    *(s32 *) (paramsPtr + 0x1C) = 0;
    *(s32 *) (paramsPtr + 0x20) = 0;
    ControllerParams_SetType(paramsPtr, 0x2D);
    *(u16 *) (paramsPtr + 0x10) = 0x2A;
    *(u16 *) (paramsPtr + 0x12) = 0x2A0;
    noPosition                  = &data_02138ee8;
    *(s32 *) (paramsPtr + 0x18) = noPosition[0];
    sp[0]                       = noPosition[1];
    *(s32 *) (paramsPtr + 0x1C) = noPosition[1];
    sp[1]                       = noPosition[2];
    *(s32 *) (paramsPtr + 0x20) = noPosition[2];
    s                           = 0;
    *(s32 *) (paramsPtr + 0x24) = s;
    *(u8 *) (paramsPtr + 0x14)  = 0;
    *(u16 *) (self + 0x10)      = 0x2D;
    ((VA *) self)->f3(*(s32 *) (arg1 + 4));
    return self;
}
