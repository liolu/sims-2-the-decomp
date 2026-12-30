/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
void *Mem_New(s32, s32, s32);
void *Particle_RisingEmitterCtor(void *, s32 *, s16 *, s32);

/* Creates effect 2: rising particles with images 0xD26 and 0xD25; args = {followed actor, duration}. */
void Particle_CreateDualRisingEffect(void **slot, s32 *args) {
    s16 ids[2];
    volatile s32 a[3];
    volatile s32 b[3];
    s32 startPos[3];
    void *emitterMem;
    ParticleEmitter *emitter;

    startPos[0] = 0;
    startPos[1] = 0;
    startPos[2] = 0;
    ids[0]      = 0xd26;
    ids[1]      = 0xd25;
    emitterMem  = Mem_New(0x1d4, 3, 4);
    if (emitterMem != NULL) {
        emitterMem = Particle_RisingEmitterCtor(emitterMem, startPos, ids, 2);
    }
    *slot               = emitterMem;
    ((u8 *) emitter)    = (u8 *) *slot;
    emitter->effectType = 2;
    emitter->followed   = args[0];
    a[0]                = 0x200;
    b[0]                = 0x200;
    emitter->unk_2C     = 0x200;
    a[1]                = 0x400;
    b[1]                = 0x400;
    emitter->unk_30     = 0x400;
    a[2]                = 0x19000;
    b[2]                = 0x19000;
    emitter->lifetime   = 0x19000;
    emitter->duration   = args[1];
}
