/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern GameWorld *gWorld;
extern u8 gCamera;

typedef struct {
    s32 v;
} W;
extern s32 Random_GetRangeFast();
extern void Particle_Spawn(void *, void *, void *, W, s32, s32, s32, s32);

/* Emits falling particles around the player, within 20 units and at a height of 23. */
void Particle_EmitFalling(u8 *emitter) {
    volatile s32 frame[39];
    s32 *playerPos;
    s32 scaleValue;
    s32 zero;
    s32 v, w, offset;
    u32 idx;
    s32 t;

    playerPos                            = (s32 *) &gWorld->player->pos.x;
    v                                    = playerPos[0];
    frame[18]                            = v;
    *(s32 *) emitter                     = v;
    v                                    = playerPos[1];
    frame[19]                            = v;
    ((ParticleEmitter *) emitter)->unk_4 = v;
    v                                    = playerPos[2];
    frame[20]                            = v;
    ((ParticleEmitter *) emitter)->unk_8 = v;
    v                                    = 0x1000;
    frame[0]                             = v;
    frame[9]                             = v;
    ((ParticleEmitter *) emitter)->spawnTimer += 0x1000;
    v         = ((ParticleEmitter *) emitter)->spawnPeriod;
    frame[17] = v;
    if (((ParticleEmitter *) emitter)->spawnTimer < v) {
        return;
    }
    scaleValue = 0x199;
    zero       = 0;
    do {
        frame[30] = zero;
        frame[31] = zero;
        frame[32] = zero;
        frame[27] = zero;
        frame[28] = zero;
        frame[29] = zero;
        frame[36] = scaleValue;
        frame[37] = scaleValue;
        frame[38] = scaleValue;
        frame[30] = scaleValue;
        frame[21] = scaleValue;
        frame[31] = scaleValue;
        frame[22] = scaleValue;
        frame[32] = scaleValue;
        t         = ((ParticleEmitter *) emitter)->unk_38 >> 12;
        offset    = Random_GetRangeFast(0 - t, t);
        v         = offset << 12;
        frame[2]  = v;
        frame[23] = v;
        w         = *(s32 *) emitter + v;
        frame[1]  = w;
        frame[10] = w;
        frame[27] = w;
        v         = ((ParticleEmitter *) emitter)->unk_3C;
        frame[4]  = v;
        frame[24] = v;
        w         = ((ParticleEmitter *) emitter)->unk_4 + v;
        frame[3]  = w;
        frame[11] = w;
        frame[28] = w;
        t         = ((ParticleEmitter *) emitter)->unk_38 >> 12;
        offset    = Random_GetRangeFast(0 - t, t);
        v         = offset << 12;
        frame[6]  = v;
        frame[25] = v;
        w         = ((ParticleEmitter *) emitter)->unk_8 + v;
        frame[5]  = w;
        frame[12] = w;
        frame[29] = w;
        frame[33] = zero;
        frame[34] = zero;
        frame[35] = zero;
        frame[7]  = zero;
        frame[13] = zero;
        frame[33] = zero;
        frame[8]  = zero;
        frame[14] = zero;
        frame[35] = zero;
        v         = *(s32 *) ((u8 *) &gCamera + 0x10);
        frame[15] = v;
        frame[34] = v;
        idx       = Random_GetRangeFast(0, ((ParticleEmitter *) emitter)->textureCount) & 0xFF;
        Particle_Spawn((void *) &frame[27], (void *) &frame[33], (void *) &frame[30],
                       *(W *) &((ParticleEmitter *) emitter)->lifetime, ((ParticleEmitter *) emitter)->stepFunc,
                       *(u16 *) (emitter + idx * 2 + 0x24), (s32) emitter, idx);
        v                                         = ((ParticleEmitter *) emitter)->spawnPeriod;
        frame[16]                                 = v;
        ((ParticleEmitter *) emitter)->spawnTimer = ((ParticleEmitter *) emitter)->spawnTimer - v;
        v                                         = ((ParticleEmitter *) emitter)->spawnPeriod;
        frame[26]                                 = v;
    } while (((ParticleEmitter *) emitter)->spawnTimer >= v);
}
