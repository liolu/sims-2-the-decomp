/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 v;
} W;
extern void Particle_EmitterCtor(void *, W, void *, void *, s32, s32, s32);
extern void Particle_StepProjectile(void);

/* Builds a projectile emitter (texture 0x21D4) attached to an actor. */
void *Particle_ProjectileEmitterCtor(ParticleEmitter *emitter, s32 *startPos, s32 textureList, s32 count) {
    volatile s32 frame[22];
    s32 a, b, c;
    frame[1]  = 0x1E000;
    a         = startPos[0];
    frame[16] = a;
    frame[19] = a;
    b         = startPos[1];
    frame[17] = b;
    frame[20] = b;
    c         = startPos[2];
    frame[18] = c;
    frame[21] = c;
    frame[0]  = 0x1000;
    Particle_EmitterCtor(emitter, *(W *) (frame + 0), (void *) Particle_StepProjectile, (void *) (frame + 19), 0x1E000,
                         textureList, count);
    emitter->active     = 0;
    emitter->effectType = 3;
    emitter->followed   = 0;
    frame[2]            = 0x1E000;
    frame[9]            = 0x1E000;
    emitter->lifetime   = 0x1E000;
    frame[3]            = 0x60;
    frame[10]           = 0x60;
    emitter->unk_2C     = 0x60;
    frame[4]            = 0x40;
    frame[11]           = 0x40;
    emitter->unk_30     = 0x40;
    frame[5]            = 0x10;
    frame[12]           = 0x10;
    emitter->unk_34     = 0x10;
    frame[6]            = 0x1000;
    frame[13]           = 0x1000;
    emitter->unk_38     = 0x1000;
    frame[7]            = 0x1000;
    frame[14]           = 0x1000;
    emitter->unk_3C     = 0x1000;
    frame[8]            = 0x1000;
    frame[15]           = 0x1000;
    emitter->unk_40     = 0x1000;
    return emitter;
}
