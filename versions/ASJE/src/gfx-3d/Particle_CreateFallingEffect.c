/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void *Mem_New(s32, s32, s32);
void *Particle_FallingEmitterCtor(void *, void *, void *, s32);

/* Creates effect 0: falling particles, image 0x1D92, zero start position; writes the emitter to *slot. */
void Particle_CreateFallingEffect(void **slot) {
    u16 textureId;
    s32 startPos[3];
    void *emitter;
    startPos[0] = 0;
    startPos[1] = 0;
    startPos[2] = 0;
    textureId   = 0x1D92;
    emitter     = Mem_New(0x1D0, 3, 4);
    if (emitter != NULL) {
        emitter = Particle_FallingEmitterCtor(emitter, startPos, &textureId, 1);
    }
    *slot = emitter;
}
