#include "m2c.h"

/* Looks for the effect of type type in the two slots; returns its index, or 2 if absent. */
u32 Particle_FindEffect(s32 *slots, s32 type) {
    u8 i;
    s32 *emitter;
    for (i = 0; i < 2; i++) {
        emitter = ((s32 **) slots)[i];
        if (emitter != NULL && type == emitter[0x1C8 / 4]) {
            return i;
        }
    }
    return 2;
}
