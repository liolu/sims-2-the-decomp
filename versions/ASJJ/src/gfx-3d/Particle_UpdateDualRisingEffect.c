#include "m2c.h"

M2C_UNK Particle_EmitRising();

/* Update of effect 2 (table gParticleUpdateFuncs): emits new rising particles. */
void Particle_UpdateDualRisingEffect(void) {
    Particle_EmitRising();
}
