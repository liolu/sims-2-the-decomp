/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern u8 data_0213d5b0;
extern u32 data_0213d5c0;

/* Removes all the live particles created by emitter emitter. */
void Particle_KillByEmitter(s32 emitter) {
    u32 i;
    u8 **particles;
    Particle *particle;
    for (i = 0; i < data_0213d5c0;) {
        particles         = *(u8 ***) &data_0213d5b0;
        ((u8 *) particle) = particles[i];
        if (particle->emitter != emitter) {
            i += 1;
        } else {
            data_0213d5c0 -= 1;
            particles[i]             = particles[data_0213d5c0];
            particles                = *(u8 ***) &data_0213d5b0;
            particles[data_0213d5c0] = ((u8 *) particle);
        }
    }
}
