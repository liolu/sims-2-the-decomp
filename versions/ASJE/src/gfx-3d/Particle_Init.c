/* compiler: 1.2/sp2p3 */
#include "m2c.h"
void Particle_Shutdown(void);
s32 Mem_AllocZeroed(s32 a, s32 b, s32 c);
void *Mem_New(s32 a, s32 b, s32 c);
void Vec3_Clear(void *p);
void Vec3_CtorZero(void *p);
void Fx_EmptyCtor(void *p);
void Mtx_CtorEmpty(void *p);
extern s32 data_0213d5b4;
extern s32 data_0213d5b0;
extern s32 data_0213d5c8;
extern s32 data_0213d5c4;
extern s32 data_0213d5b8;
extern s32 data_0213d5c0;

/* Allocates the particle system for maxEmitters emitters and maxParticles particles (2 and 80 in the game). */
void Particle_Init(s32 maxEmitters, s32 maxParticles) {
    s32 i;
    u8 *particle;
    u32 zero;

    zero = 0;
    if ((data_0213d5b4 != 0) || (data_0213d5b0 != 0) || (data_0213d5c8 != 0)) {
        Particle_Shutdown();
    }
    data_0213d5c0 = 0;
    data_0213d5c4 = maxParticles;
    data_0213d5b8 = maxEmitters;
    data_0213d5b0 = Mem_AllocZeroed(maxParticles << 2, 3, 4);
    data_0213d5c8 = Mem_AllocZeroed(maxEmitters << 2, 3, 4);
    data_0213d5b4 = 0;
    if ((u32) data_0213d5c4 <= zero) {
        return;
    }
    i = 0;
    do {
        particle = (u8 *) Mem_New(0x8C, 3, 4);
        if (particle != 0) {
            Vec3_Clear(particle);
            Vec3_Clear(particle + 0xC);
            Vec3_Clear(particle + 0x18);
            Vec3_CtorZero(particle + 0x24);
            Fx_EmptyCtor(particle + 0x30);
            Fx_EmptyCtor(particle + 0x34);
            Fx_EmptyCtor(particle + 0x38);
            Mtx_CtorEmpty(particle + 0x48);
        }
        ((s32 *) data_0213d5b0)[i] = (s32) particle;
        i += 1;
    } while ((u32) i < (u32) data_0213d5c4);
}
