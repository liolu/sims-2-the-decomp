#include "m2c.h"

M2C_UNK Particle_EmitProjectiles();

/* Update of effect 3 (table gParticleUpdateFuncs): emits new projectiles. */
void Particle_UpdateProjectileEffect(void) {
    Particle_EmitProjectiles();
}
