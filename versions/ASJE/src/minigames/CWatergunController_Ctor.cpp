/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(void *a);
};

extern "C" void CController_Ctor(void *, void *, void *);
extern "C" void ControllerParams_Ctor(void *);
extern "C" void ControllerParams_SetType(void *, s32);
extern "C" void *Mem_New(s32, s32, s32);
extern "C" void *CActorObject_CtorFromId(void *, s32);
extern "C" s32 Particle_FindEffect(s32, M2C_UNK);
extern "C" u8 CWatergunController_vtable;
extern "C" u8 gCamera;
extern "C" s32 gParticleEffects;

/* Constructor of controller 17: puts the water gun in the player's hand (object 0xFA), saves the camera state at
 * +0x2C and attaches particle emitter 3 to the gun. */
extern "C" void *CWatergunController_Ctor(void *self, void *params) {
    void *gun;
    u8 *ptr;
    u8 *ownParams;
    void *creator;
    s32 effect;

    creator = params;
    CController_Ctor(self, creator, (u8 *) self + 0x18);
    ownParams     = (u8 *) self + 0x18;
    *(u8 **) self = &CWatergunController_vtable;
    ControllerParams_Ctor(ownParams);
    ControllerParams_SetType(ownParams, 0x11);
    *(u16 *) ((u8 *) self + 0x10) = 0x11;
    ((VA *) self)->f3(*(void **) ((u8 *) creator + 4));
    *(u8 *) ((u8 *) self + 0x30)  = 0;
    *(u8 *) ((u8 *) self + 0x31)  = 1;
    *(s32 *) ((u8 *) self + 0x28) = 0;
    *(u8 *) ((u8 *) self + 0x31)  = 1;
    *(s32 *) ((u8 *) self + 0x34) = 0;
    *(s32 *) ((u8 *) self + 0x2C) = *(s32 *) (&gCamera + 0x264);
    gun                           = Mem_New(0x214, 3, 4);
    if (gun != NULL) {
        gun = CActorObject_CtorFromId(gun, 0xFA);
    }
    *(void **) (*(u8 **) ((u8 *) self + 4) + 0x1C) = gun;
    ptr                                            = *(u8 **) (*(u8 **) ((u8 *) self + 4) + 0x1C);
    *(s32 *) (ptr + 4)                             = *(s32 *) (ptr + 4) & ~4;
    effect                                         = Particle_FindEffect(gParticleEffects, 3);
    ptr                                            = *(u8 **) ((u32) gParticleEffects + effect * 4);
    *(s8 *) (ptr + 0x1D4)                          = 0;
    *(void **) (ptr + 0x1D0)                       = *(void **) (*(u8 **) ((u8 *) self + 4) + 0x1C);
    return self;
}
