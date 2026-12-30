/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void Mem_Free(void *);
void Mem_Delete(void *);
void Particle_EmitterDtor(void *);
void ModelAnim_Unload(void *);
extern void **data_0213d1d0;
extern void *data_0213d1d4;
extern u32 data_0213d1d8;
extern s32 data_0213d1dc;
extern s32 data_0213d1e0;
extern u32 data_0213d1e4;
extern u8 **data_0213d1e8;

/* Frees the emitter and particle arrays of the particle system. */
void Particle_Shutdown(void) {
    u32 i;
    u32 j;
    u8 k;
    ParticleEmitter *emitter;

    i = 0;
    if (data_0213d1d8 > i) {
        do {
            ((u8 *) emitter) = data_0213d1e8[i];
            if (emitter != 0) {
                k = 0;
                if (emitter->textureCount > k) {
                    do {
                        ModelAnim_Unload((u8 *) emitter + 0x48 + k * 0xc0);
                        k += 1;
                        ((u8 *) emitter) = data_0213d1e8[i];
                    } while (k < emitter->textureCount);
                }
                if (emitter != 0) {
                    Particle_EmitterDtor(emitter);
                    Mem_Delete(emitter);
                }
                data_0213d1e8[i] = 0;
            }
            i += 1;
        } while (i < data_0213d1d8);
    }
    j             = 0;
    data_0213d1dc = 0;
    if (data_0213d1d0 != 0) {
        if (data_0213d1e4 > j) {
            do {
                Mem_Delete(data_0213d1d0[j]);
                j += 1;
            } while (j < data_0213d1e4);
        }
        Mem_Free(data_0213d1d0);
        data_0213d1d0 = 0;
    }
    if (data_0213d1e8 != 0) {
        Mem_Free(data_0213d1e8);
        data_0213d1e8 = 0;
    }
    data_0213d1e0 = 0;
    if (data_0213d1d4 != 0) {
        Mem_Free(data_0213d1d4);
        data_0213d1d4 = 0;
    }
    data_0213d1e4 = 0;
}
