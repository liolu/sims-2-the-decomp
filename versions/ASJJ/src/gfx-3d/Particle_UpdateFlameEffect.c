/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Particle_EmitRising();

/* Update of effect 1: emits rising particles and decrements its remaining duration (+0x44). */
void Particle_UpdateFlameEffect(void *emitter) {
    s32 temp_r0;

    Particle_EmitRising();
    temp_r0 = M2C_FIELD(emitter, s32 *, 0x44);
    if (temp_r0 > 0) {
        M2C_FIELD(emitter, s32 *, 0x44) = (s32) (temp_r0 - 1);
    }
}
