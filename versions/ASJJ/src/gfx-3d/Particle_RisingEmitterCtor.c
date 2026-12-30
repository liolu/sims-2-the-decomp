/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 v;
} W;
typedef struct {
    W w;
    s32 a[6];
    s32 b[5];
    s32 c[3];
    s32 d[3];
} FR;

extern void Particle_StepRising(void);
void Particle_EmitterCtor(void *, W, void *, s32 *, s32, s32, s32);

/* Builds a rising particle emitter whose movement function is Particle_StepRising. */
u8 *Particle_RisingEmitterCtor(ParticleEmitter *emitter, s32 *startPos, s32 textureList, s32 count) {
    FR frame;
    s32 x, y, z;

    frame.a[0] = 0x28000;
    x          = startPos[0];
    frame.c[0] = x;
    frame.d[0] = x;
    y          = startPos[1];
    frame.c[1] = y;
    frame.d[1] = y;
    z          = startPos[2];
    frame.c[2] = z;
    frame.d[2] = z;
    frame.w.v  = 0x1333;
    Particle_EmitterCtor(emitter, frame.w, (void *) Particle_StepRising, frame.d, 0x28000, textureList, count);
    emitter->effectType = 1;
    emitter->followed   = 0;
    frame.a[1]          = 0x28000;
    frame.b[0]          = 0x28000;
    emitter->lifetime   = 0x28000;
    frame.a[2]          = 0x400;
    frame.b[1]          = 0x400;
    emitter->unk_2C     = 0x400;
    frame.a[3]          = 0x800;
    frame.b[2]          = 0x800;
    emitter->unk_30     = 0x800;
    frame.a[4]          = 0x100;
    frame.b[3]          = 0x100;
    emitter->unk_34     = 0x100;
    frame.a[5]          = 0x1333;
    frame.b[4]          = 0x1333;
    emitter->unk_40     = 0x1333;
    return ((u8 *) emitter);
}
