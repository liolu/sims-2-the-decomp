#include "m2c.h"

M2C_UNK Particle_EmitFalling();

/* Update of effect 0 (table gParticleUpdateFuncs): emits new falling particles. */
void Particle_UpdateFallingEffect(void) {
    Particle_EmitFalling();
}
