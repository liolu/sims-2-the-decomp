/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

extern "C" void CController_Ctor(void *, void *, s32);
extern "C" void ControllerParams_Ctor(void *);
extern "C" void ControllerParams_SetType(void *, s32);
extern "C" u8 CRunScriptController_vtable;

/* Constructor of the controller that runs a room script (type 0x30): group and script default to 0. */
extern "C" void *CRunScriptController_Ctor(u8 *self, u8 *arg1) {
    u8 *paramsPtr;

    CController_Ctor(self, arg1, (s32) (self + 0x18));
    paramsPtr       = self + 0x18;
    *(void **) self = (void *) &CRunScriptController_vtable;
    ControllerParams_Ctor(paramsPtr);
    ControllerParams_SetType(paramsPtr, 0x30);
    paramsPtr[0x10]        = 0;
    paramsPtr[0x11]        = 0;
    *(u16 *) (self + 0x10) = 0x30;
    ((VA *) self)->f3(*(s32 *) (arg1 + 4));
    self[0x2C]             = 0;
    self[0x2D]             = 0;
    *(s32 *) (self + 0x30) = 0;
    return self;
}
