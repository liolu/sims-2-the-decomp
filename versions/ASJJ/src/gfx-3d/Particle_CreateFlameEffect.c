/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
void *Mem_New(s32, s32, s32);
void *Particle_RisingEmitterCtor(void *, s32 *, s16 *, s32);

/* Creates effect 1: rising particles, image 0x1D91, used by the flame controller; args = {followed actor, duration
 * in frames}. */
void Particle_CreateFlameEffect(void **slot, u8 *args) {
    s16 textureId;
    s32 startPos[3];
    void *mem;
    ParticleEmitter *emitter;

    startPos[0] = 0;
    startPos[1] = 0;
    startPos[2] = 0;
    textureId   = 0x1D91;
    mem         = Mem_New(0x1D4, 3, 4);
    if (mem != NULL) {
        mem = Particle_RisingEmitterCtor(mem, startPos, &textureId, 1);
    }
    *slot             = mem;
    ((u8 *) emitter)  = (u8 *) *slot;
    emitter->followed = *(s32 *) args;
    emitter->duration = *(s32 *) (args + 4);
}
