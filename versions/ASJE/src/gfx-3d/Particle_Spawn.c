/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern s32 data_0213d5c0;
extern s32 data_0213d5c4;
extern u8 *data_0213d5b0;

/* Creates a particle in a free slot with position, velocity, scale, lifetime and source emitter. */
void Particle_Spawn(volatile u32 *a, u32 *velocity, u32 *scale, volatile s32 life, s32 step, s32 textureId, s32 emitter,
                    u8 textureIndex) {
    volatile s32 frame[15];
    s32 slot;
    Particle *particle;
    u32 t;

    if (data_0213d5c0 == data_0213d5c4) {
        return;
    }
    slot                   = data_0213d5c0;
    ((u8 *) particle)      = ((u8 **) data_0213d5b0)[slot];
    t                      = a[0];
    frame[6]               = t;
    particle->pos          = t;
    t                      = a[1];
    frame[7]               = t;
    particle->unk_4        = t;
    t                      = a[2];
    frame[8]               = t;
    particle->unk_8        = t;
    t                      = velocity[0];
    frame[9]               = t;
    particle->velocity     = t;
    t                      = velocity[1];
    frame[10]              = t;
    particle->unk_10       = t;
    t                      = velocity[2];
    frame[11]              = t;
    particle->unk_14       = t;
    particle->timeLeft     = life;
    particle->stepFunc     = step;
    particle->emitter      = emitter;
    t                      = scale[0];
    frame[12]              = t;
    particle->scale        = t;
    t                      = scale[1];
    frame[13]              = t;
    particle->unk_1C       = t;
    t                      = scale[2];
    frame[14]              = t;
    particle->unk_20       = t;
    frame[0]               = 0x5A000;
    frame[3]               = 0x5A000;
    particle->rot          = 0x5A000;
    frame[1]               = 0;
    frame[4]               = 0;
    particle->unk_34       = 0;
    frame[2]               = 0;
    frame[5]               = 0;
    particle->unk_38       = 0;
    particle->textureIndex = textureIndex;
    data_0213d5c0          = data_0213d5c0 + 1;
}
