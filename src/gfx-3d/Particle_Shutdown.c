/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void Mem_Free(void *);
void Mem_Delete(void *);
void Particle_EmitterDtor(void *);
void ModelAnim_Unload(void *);
extern void **data_0213d6f0;
extern void *data_0213d6f4;
extern u32 data_0213d6f8;
extern s32 data_0213d6fc;
extern s32 data_0213d700;
extern u32 data_0213d704;
extern u8 **data_0213d708;

/* Frees the emitter and particle arrays of the particle system. */
void Particle_Shutdown(void) {
    u32 i;
    u32 j;
    u8 k;
    ParticleEmitter *emitter;

    i = 0;
    if (data_0213d6f8 > i) {
        do {
            ((u8 *) emitter) = data_0213d708[i];
            if (emitter != 0) {
                k = 0;
                if (emitter->textureCount > k) {
                    do {
                        ModelAnim_Unload((u8 *) emitter + 0x48 + k * 0xc0);
                        k += 1;
                        ((u8 *) emitter) = data_0213d708[i];
                    } while (k < emitter->textureCount);
                }
                if (emitter != 0) {
                    Particle_EmitterDtor(emitter);
                    Mem_Delete(emitter);
                }
                data_0213d708[i] = 0;
            }
            i += 1;
        } while (i < data_0213d6f8);
    }
    j             = 0;
    data_0213d6fc = 0;
    if (data_0213d6f0 != 0) {
        if (data_0213d704 > j) {
            do {
                Mem_Delete(data_0213d6f0[j]);
                j += 1;
            } while (j < data_0213d704);
        }
        Mem_Free(data_0213d6f0);
        data_0213d6f0 = 0;
    }
    if (data_0213d708 != 0) {
        Mem_Free(data_0213d708);
        data_0213d708 = 0;
    }
    data_0213d700 = 0;
    if (data_0213d6f4 != 0) {
        Mem_Free(data_0213d6f4);
        data_0213d6f4 = 0;
    }
    data_0213d704 = 0;
}
