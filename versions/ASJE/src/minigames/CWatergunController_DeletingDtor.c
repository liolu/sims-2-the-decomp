/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Actor_PlayAnim(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
M2C_UNK CController_BaseDtor(void *);
M2C_UNK ControllerParams_Dtor(void *);
M2C_UNK Mem_Delete(void *);
s32 Particle_FindEffect(s32, M2C_UNK);
M2C_UNK Camera_OnStateChange();
extern u8 CWatergunController_vtable;
extern u8 gCamera;
extern s32 gParticleEffects;

/* Deleting destructor: restores the camera state, stops the particle jet, removes the held gun (actor +0x1C) and
 * frees the memory. */
void *CWatergunController_DeletingDtor(void *self) {
    s32 savedCamera;
    u8 *emitter;
    u8 *gun;

    *(u8 **) self = &CWatergunController_vtable;
    savedCamera   = *(s32 *) ((u8 *) self + 0x2C);
    if ((savedCamera != 5) && (*(s32 *) (&gCamera + 0x264) == 5)) {
        *(s32 *) (&gCamera + 0x268) = *(s32 *) (&gCamera + 0x264);
        *(s32 *) (&gCamera + 0x264) = savedCamera;
        Camera_OnStateChange();
    }
    emitter                    = *(u8 **) ((u32) gParticleEffects + (u32) Particle_FindEffect(gParticleEffects, 3) * 4);
    *(s8 *) (emitter + 0x1D4)  = 0;
    *(s32 *) (emitter + 0x1D0) = 0;
    Actor_PlayAnim(*(void **) ((u8 *) self + 4), 0, 0, 1, 0);
    gun = *(u8 **) (*(u8 **) ((u8 *) self + 4) + 0x1C);
    if (gun != NULL) {
        *(s32 *) (gun + 4)                           = *(s32 *) (gun + 4) | 0x82;
        *(u8 **) (*(u8 **) ((u8 *) self + 4) + 0x1C) = NULL;
    }
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
