/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct Part0204a6ec {
    u8 data[0xC0];
} Part0204a6ec;

extern u32 data_0213d6f8;
extern u32 data_0213d6fc;
extern u8 **data_0213d708;
void ModelAnim_Unload(void *);

/* Removes emitter emitter from the global array of emitters updated each frame. */
void Particle_UnregisterEmitter(ParticleEmitter *emitter) {
    u32 i;
    for (i = 0; i < emitter->textureCount; i++) {
        ModelAnim_Unload(&((Part0204a6ec *) ((u8 *) emitter + 0x48))[i]);
    }
    for (i = 0; i < data_0213d6f8; i++) {
        if (data_0213d708[i] == ((u8 *) emitter)) {
            data_0213d708[i] = NULL;
            data_0213d6fc--;
            return;
        }
    }
}
