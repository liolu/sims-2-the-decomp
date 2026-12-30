/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 b);
};

extern "C" void CController_Ctor(void *a, void *b, void *c);
extern "C" void ControllerParams_Ctor(void *a);
extern "C" void ControllerParams_SetType(void *a, s32 b);
extern "C" u8 CNPCConverseController_vtable;

/* Constructor of the chat controller between two NPCs (type 0x17): no partner by default. */
extern "C" void *CNPCConverseController_Ctor(void *self, void *arg1) {
    CController_Ctor(self, arg1, (u8 *) self + 0x18);
    u8 *temp_r4     = (u8 *) self + 0x18;
    *(void **) self = (void *) &CNPCConverseController_vtable;
    ControllerParams_Ctor(temp_r4);
    ControllerParams_SetType(temp_r4, 0x17);
    *(s32 *) (temp_r4 + 0x10)     = 0;
    *(s16 *) ((u8 *) self + 0x10) = 0x17;
    ((VA *) self)->f3(*(s32 *) ((u8 *) arg1 + 4));
    return self;
}
