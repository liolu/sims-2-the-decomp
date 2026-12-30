#include "m2c.h"
extern s32 gParticleEffects;

/* Constructor of the array of the room's two effects: empties it and stores it in gParticleEffects. */
void Particle_EffectsCtor(s32 slots) {
    u8 slot;
    slot             = 0;
    gParticleEffects = slots;
    do {
        *(s32 *) (slots + (slot * 4)) = 0;
        slot += 1;
    } while ((u32) slot < 2U);
}
