/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Particle_UnregisterEmitter(s32);
M2C_UNK Particle_KillByEmitter();
M2C_UNK __cxa_vec_cleanup(s32, M2C_UNK, M2C_UNK, M2C_UNK *);
extern M2C_UNK ModelAnim_Dtor;

/* Destroys an emitter: removes it from the list, deletes its particles and frees its textures. */
s32 Particle_EmitterDtor(s32 emitter) {
    Particle_KillByEmitter();
    Particle_UnregisterEmitter(emitter);
    __cxa_vec_cleanup(emitter + 0x48, 2, 0xC0, &ModelAnim_Dtor);
    return emitter;
}
