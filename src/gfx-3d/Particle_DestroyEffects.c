/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Particle_EmitterDtor(void *p);
void Mem_Delete(void *p);

/* Destroys both particle effects of the room (slots = array gParticleEffects) and empties their slots. */
void Particle_DestroyEffects(void **slots) {
    void *empty;
    u8 i;
    void *emitter;
    volatile s32 pad;

    i     = 0;
    empty = 0;
    do {
        emitter = slots[i];
        if (emitter != NULL) {
            if (emitter != NULL) {
                Particle_EmitterDtor(emitter);
                Mem_Delete(emitter);
            }
        }
        slots[i] = empty;
        i        = i + 1;
    } while (i < 2);
}
