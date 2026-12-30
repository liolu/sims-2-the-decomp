/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void *gParticleStartFuncs;

/* Starts effectType effectType (0 to 3, table gParticleStartFuncs) with parameters args in a free slot; returns
 * the slot, or 2 if all are taken. */
u8 Particle_StartEffect(void **slots, s32 effectType, s32 args) {
    u8 i;

    i = 0;
    do {
        if (slots[i] == NULL) {
            ((void (*)(void *, s32))((void **) &gParticleStartFuncs)[effectType])(&slots[i], args);
            break;
        }
        i = i + 1;
    } while (i < 2);
    return i;
}
