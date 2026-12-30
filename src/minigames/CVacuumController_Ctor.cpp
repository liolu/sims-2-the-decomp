/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);
void *Mem_New(s32, s32, s32);
void *CActorObject_CtorFromId(void *, s32);
M2C_UNK Actor_PlayAnim(void *, s32, s32, s32, s32);
extern M2C_UNK CVacuumController_vtable;
}
struct VC {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of controller 19: puts the vacuum in the player's hand (object 0xFF, actor +0x1C) and plays the draw
 * animation 0x4B. */
extern "C" void *CVacuumController_Ctor(void *self, void *params) {
    void *ownParams;
    void *vacuum;
    void *held;
    CController_Ctor(self, params, (u8 *) self + 0x18);
    ownParams          = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CVacuumController_vtable;
    ControllerParams_Ctor(ownParams);
    ControllerParams_SetType(ownParams, 0x13);
    *(s16 *) ((u8 *) self + 0x10) = 0x13;
    ((VC *) self)->f3(*(s32 *) ((u8 *) params + 4));
    *(s8 *) ((u8 *) self + 0x2C)  = 0;
    *(s8 *) ((u8 *) self + 0x2D)  = 1;
    *(s32 *) ((u8 *) self + 0x28) = 0;
    *(s8 *) ((u8 *) self + 0x2D)  = 1;
    *(s32 *) ((u8 *) self + 0x30) = 0;
    vacuum                        = Mem_New(0x214, 3, 4);
    if (vacuum != 0) {
        vacuum = CActorObject_CtorFromId(vacuum, 0xFF);
    }
    *(void **) (*(u8 **) ((u8 *) self + 4) + 0x1C) = vacuum;
    held                                           = *(void **) (*(u8 **) ((u8 *) self + 4) + 0x1C);
    *(s32 *) ((u8 *) held + 4)                     = (s32) (*(s32 *) ((u8 *) held + 4) & ~4);
    Actor_PlayAnim(vacuum, 0x87, 0, 1, 0);
    Actor_PlayAnim(*(void **) ((u8 *) self + 4), 0x4B, 0, 1, 0);
    return self;
}
