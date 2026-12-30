/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK CCreateControllerParams_Ctor(void *);
extern M2C_UNK CCreateController_vtable;
}
struct VE {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the object creation controller (type 0x29): prepares default parameters then reads those of
 * initData. */
extern "C" void *CCreateController_Ctor(void *self, void *initData) {
    CController_Ctor(self, initData, (u8 *) self + 0x18);
    *(M2C_UNK **) self = (M2C_UNK *) &CCreateController_vtable;
    CCreateControllerParams_Ctor((u8 *) self + 0x18);
    *(s16 *) ((u8 *) self + 0x10) = 0x29;
    ((VE *) self)->f3(*(s32 *) ((u8 *) initData + 4));
    return self;
}
