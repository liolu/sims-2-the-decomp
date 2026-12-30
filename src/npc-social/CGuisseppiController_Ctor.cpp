/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK Actor_AddController(void *, s32, void *, void *);
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Dtor(void *);
M2C_UNK ControllerParams_Ctor(void *);
M2C_UNK CRandomWalkControllerParams_Ctor(void *);
extern M2C_UNK CGuisseppiController_vtable;
}
struct VC {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the controller for the ordinary behaviour of hotel NPCs (type 0xC): no target object (+0x44) nor
 * door (+0x48), then starts a random walk (type 0xA). */
extern "C" void *CGuisseppiController_Ctor(void *self, void *owner) {
    volatile s32 walkParams[10];
    void *params;
    CController_Ctor(self, owner, (u8 *) self + 0x18);
    params             = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CGuisseppiController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0xC);
    *(s8 *) ((u8 *) params + 0x10)  = 1;
    *(s32 *) ((u8 *) params + 0x18) = 9;
    *(s32 *) ((u8 *) params + 0x14) = *(s32 *) ((u8 *) params + 0x18);
    *(s16 *) ((u8 *) self + 0x10)   = 0xC;
    ((VC *) self)->f3(*(s32 *) ((u8 *) owner + 4));
    *(s8 *) ((u8 *) self + 0x34)  = 0;
    *(s8 *) ((u8 *) self + 0x35)  = 0;
    *(s32 *) ((u8 *) self + 0x38) = 0;
    *(s32 *) ((u8 *) self + 0x3C) = 0;
    *(s16 *) ((u8 *) self + 0x4C) = -1;
    *(s32 *) ((u8 *) self + 0x48) = 0;
    *(s32 *) ((u8 *) self + 0x44) = 0;
    CRandomWalkControllerParams_Ctor((void *) walkParams);
    Actor_AddController(*(void **) ((u8 *) self + 4), 0xA, (void *) walkParams, self);
    ControllerParams_Dtor((void *) walkParams);
    return self;
}
