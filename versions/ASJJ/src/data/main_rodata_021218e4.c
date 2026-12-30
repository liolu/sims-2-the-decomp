/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 Particle_UpdateProjectileEffect[];
extern u8 Particle_UpdateDualRisingEffect[];
extern u8 Particle_UpdateFlameEffect[];
extern u8 Particle_UpdateFallingEffect[];

const u32 gParticleUpdateFuncs[4] = {(u32) &Particle_UpdateFallingEffect, (u32) &Particle_UpdateFlameEffect,
                                     (u32) &Particle_UpdateDualRisingEffect, (u32) &Particle_UpdateProjectileEffect};
