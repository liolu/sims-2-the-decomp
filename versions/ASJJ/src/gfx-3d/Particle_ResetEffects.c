/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Particle_EmitterDtor(void *);
void Mem_Delete(void *);
void Particle_Init(s32, s32);

/* Removes the running effects and prepares the system for 2 emitters and 80 particles. */
void Particle_ResetEffects(void **slots) {
    u8 i;
    void *emitter;

    i = 0;
    do {
        emitter = slots[i];
        if (emitter != NULL) {
            if (emitter != NULL) {
                Particle_EmitterDtor(emitter);
                Mem_Delete(emitter);
            }
        }
        slots[i] = NULL;
        i        = i + 1;
    } while (i < 2);
    Particle_Init(2, 80);
}
