/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 Particle_CreateProjectileEffect[];
extern u8 Particle_CreateDualRisingEffect[];
extern u8 Particle_CreateFlameEffect[];
extern u8 Particle_CreateFallingEffect[];

const u32 gParticleStartFuncs[4] = {(u32) &Particle_CreateFallingEffect, (u32) &Particle_CreateFlameEffect,
                                    (u32) &Particle_CreateDualRisingEffect, (u32) &Particle_CreateProjectileEffect};
