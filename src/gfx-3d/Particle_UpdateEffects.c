/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK Mem_Delete(s32);
s32 Particle_EmitterDtor(s32);
M2C_UNK Particle_UpdateAndDraw(void);
extern void (*gParticleUpdateFuncs[])(s32);

/* Updates both effects of the room, removes those whose duration +0x44 is zero, then animates and draws the
 * particles. */
void Particle_UpdateEffects(s32 *slots) {
    u8 i;
    s32 emitter;
    s32 empty;

    i     = 0;
    empty = 0;
    do {
        emitter = slots[i];
        if (emitter != 0) {
            gParticleUpdateFuncs[*(s32 *) (emitter + 0x1C8)](emitter);
            emitter = slots[i];
            if (*(s32 *) (emitter + 0x44) == 0) {
                if (emitter != 0) {
                    Particle_EmitterDtor(emitter);
                    Mem_Delete(emitter);
                }
                slots[i] = empty;
            }
        }
        i += 1;
    } while (i < 2);
    Particle_UpdateAndDraw();
}
