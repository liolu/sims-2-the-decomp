/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CWatergunController_vtable;
extern u8 gCamera;
extern s32 gParticleEffects;

s32 Particle_FindEffect(s32, s32);
void Camera_OnStateChange(void *);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);
void CController_BaseDtor(void *);

/* Complete destructor: restores the camera state (+0x2C), stops the particle jet and removes the gun held by the
 * player. */
void *CWatergunController_Dtor(u8 *self) {
    s32 savedCamera;
    u8 *emitter;
    u8 *gun;

    *(void **) self = &CWatergunController_vtable;
    savedCamera     = *(s32 *) (self + 0x2C);
    if (savedCamera != 5 && *(s32 *) (&gCamera + 0x264) == 5) {
        *(s32 *) (&gCamera + 0x268) = *(s32 *) (&gCamera + 0x264);
        *(s32 *) (&gCamera + 0x264) = savedCamera;
        Camera_OnStateChange(&gCamera);
    }
    emitter                    = ((u8 **) gParticleEffects)[Particle_FindEffect(gParticleEffects, 3)];
    *(u8 *) (emitter + 0x1D4)  = 0;
    *(s32 *) (emitter + 0x1D0) = 0;
    Actor_PlayAnim(*(void **) (self + 4), 0, 0, 1, 0);
    gun = *(u8 **) (*(u8 **) (self + 4) + 0x1C);
    if (gun != NULL) {
        *(s32 *) (gun + 4)                      = *(s32 *) (gun + 4) | 0x82;
        *(void **) (*(u8 **) (self + 4) + 0x1C) = NULL;
    }
    ControllerParams_Dtor(self + 0x18);
    CController_BaseDtor(self);
    return self;
}
