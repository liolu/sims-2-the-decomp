/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK CWaitForControllerParams_Ctor(void *);
extern M2C_UNK CWaitForController_vtable;
}
struct VE {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the wait controller: a non-zero ignoreCancel gives type 9, which ignores message 2, otherwise
 * type 8. */
extern "C" void *CWaitForController_Ctor(void *self, void *arg1, s32 ignoreCancel) {
    s16 ctrlType;
    CController_Ctor(self, arg1, (u8 *) self + 0x18);
    *(M2C_UNK **) self = (M2C_UNK *) &CWaitForController_vtable;
    CWaitForControllerParams_Ctor((u8 *) self + 0x18);
    if (ignoreCancel != 0) {
        ctrlType = 9;
    } else {
        ctrlType = 8;
    }
    *(s16 *) ((u8 *) self + 0x10) = ctrlType;
    ((VE *) self)->f3(*(s32 *) ((u8 *) arg1 + 4));
    return self;
}
