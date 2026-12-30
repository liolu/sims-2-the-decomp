/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u32 v;
} W;
void Particle_EmitterCtor(void *a, W b, void *c, void *d);
void Particle_StepFalling(void);

/* Builds a falling particle emitter: textures, rate, lifetime and movement function Particle_StepFalling. */
u8 *Particle_FallingEmitterCtor(ParticleEmitter *emitter, u32 *startPos, s32 textureList, s32 count) {
    volatile u32 frame[25];
    u32 *words;
    u32 a0;
    u32 a1;
    u32 a2;

    frame[4]  = 0x12000;
    words     = (u32 *) emitter;
    a0        = startPos[0];
    frame[19] = a0;
    frame[22] = a0;
    a1        = startPos[1];
    frame[20] = a1;
    frame[23] = a1;
    a2        = startPos[2];
    frame[21] = a2;
    frame[24] = a2;
    frame[3]  = 0x4000;
    frame[0]  = 0x12000;
    frame[1]  = textureList;
    frame[2]  = count;
    Particle_EmitterCtor(emitter, *(W *) &frame[3], (void *) Particle_StepFalling, (void *) &frame[22]);
    emitter->effectType = 0;
    frame[5]            = 0x12000;
    frame[12]           = 0x12000;
    words[8]            = 0x12000;
    frame[6]            = 0x1400;
    frame[13]           = 0x1400;
    words[11]           = 0x1400;
    frame[7]            = 0x1600;
    frame[14]           = 0x1600;
    words[12]           = 0x1600;
    frame[8]            = 0x10;
    frame[15]           = 0x10;
    words[13]           = 0x10;
    frame[9]            = 0x14000;
    frame[16]           = 0x14000;
    words[14]           = 0x14000;
    frame[10]           = 0x17000;
    frame[17]           = 0x17000;
    words[15]           = 0x17000;
    frame[11]           = 0x4000;
    frame[18]           = 0x4000;
    words[16]           = 0x4000;
    return ((u8 *) emitter);
}
