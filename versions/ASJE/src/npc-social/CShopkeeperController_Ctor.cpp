/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" {
s32 CActor_GetBasicAnim(void *, s32);
M2C_UNK Actor_PlayAnim(void *, s32, s32, s32, s32);
M2C_UNK Actor_AddController(void *, s32, void *, void *);
M2C_UNK CController_Ctor(void *, void *, void *);
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Dtor(void *);
M2C_UNK ControllerParams_Ctor(void *);
M2C_UNK CIdleControllerParams_Ctor(void *);
s32 Random_GetUpTo(s32);
extern M2C_UNK CShopkeeperController_vtable;
}
struct VC {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

/* Constructor of the controller of shopkeepers and immobile staff (type 0x1D): plays basic animation 2 or 3 at
 * random, then adds an idle controller (type 1). */
extern "C" void *CShopkeeperController_Ctor(void *self, void *owner) {
    volatile s32 idleParams[6];
    s32 animKind;
    void *params;
    CController_Ctor(self, owner, (u8 *) self + 0x18);
    params             = (u8 *) self + 0x18;
    *(M2C_UNK **) self = (M2C_UNK *) &CShopkeeperController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x1D);
    *(s16 *) ((u8 *) self + 0x10) = 0x1D;
    ((VC *) self)->f3(*(s32 *) ((u8 *) owner + 4));
    if (Random_GetUpTo(1) != 0) {
        animKind = 2;
    } else {
        animKind = 3;
    }
    Actor_PlayAnim(*(void **) ((u8 *) self + 4), CActor_GetBasicAnim(*(void **) ((u8 *) self + 4), animKind), 0, 1, 0);
    CIdleControllerParams_Ctor((void *) idleParams);
    Actor_AddController(*(void **) ((u8 *) self + 4), 1, (void *) idleParams, self);
    ControllerParams_Dtor((void *) idleParams);
    return self;
}
