/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02083190Obj {
    u8 unk_00[0x44];
    s32 unk_44;
} Func02083190Obj;

M2C_UNK Particle_EmitRising(void *);

/* Update of effect 1: emits rising particles and decrements its remaining duration (+0x44). */
void Particle_UpdateFlameEffect(void *emitter) {
    Func02083190Obj *flame = emitter;

    Particle_EmitRising(flame);
    if (flame->unk_44 > 0) {
        flame->unk_44--;
    }
}
