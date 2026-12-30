/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
extern M2C_UNK CScriptController_vtable;
}
struct VE {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the controller that puts an actor under script control (type 0x18): mode 0 and walk animation 3
 * by default. */
extern "C" void *CScriptController_Ctor(void *self, void *arg1) {
    u8 *paramsPtr;
    CController_Ctor(self, arg1, (u8 *) self + 0x18);
    paramsPtr          = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CScriptController_vtable;
    ControllerParams_Ctor(paramsPtr);
    *(s32 *) (paramsPtr + 0x10) = 0;
    *(s32 *) (paramsPtr + 0x14) = 0;
    *(s32 *) (paramsPtr + 0x18) = 0;
    ControllerParams_SetType(paramsPtr, 0x18);
    *(s32 *) (paramsPtr + 0x1C)   = 0;
    *(s8 *) (paramsPtr + 0x22)    = 0;
    *(s8 *) (paramsPtr + 0x23)    = 0;
    *(s16 *) (paramsPtr + 0x20)   = 3;
    *(s16 *) ((u8 *) self + 0x10) = 0x18;
    ((VE *) self)->f3(*(s32 *) ((u8 *) arg1 + 4));
    *(s8 *) ((u8 *) self + 0x3C)  = 0;
    *(s8 *) ((u8 *) self + 0x3D)  = 0;
    *(s32 *) ((u8 *) self + 0x40) = 0;
    return self;
}
