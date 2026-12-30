/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK CScaleControllerParams_Ctor(void *);
extern M2C_UNK CScaleController_vtable;
}
struct VE {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the controller that gradually changes an actor's scale (type 0x47): by default shrinks its own
 * actor from scale 1 to 0 in 32 frames. */
extern "C" void *CScaleController_Ctor(void *self, void *initParams) {
    CController_Ctor(self, initParams, (u8 *) self + 0x18);
    *(M2C_UNK **) self = (M2C_UNK *) &CScaleController_vtable;
    CScaleControllerParams_Ctor((u8 *) self + 0x18);
    *(s16 *) ((u8 *) self + 0x10) = 0x47;
    ((VE *) self)->f3(*(s32 *) ((u8 *) initParams + 4));
    return self;
}
