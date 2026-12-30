/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 v;
} W;
void Particle_Spawn(s32 *, s32 *, s32 *, W, s32, s32, u8 *, s32);
u8 Random_GetRangeFast(s32, s32, s32);
extern u8 gCamera[];

/* Emits particles that rise from the emitter position, with a random offset. */
void Particle_EmitRising(ParticleEmitter *emitter) {
    volatile s32 frame[33];
    s32 *actor;
    s32 period, r0, r1, r2, idx;
    actor = (s32 *) emitter->followed;
    if (actor != 0) {
        s32 *q         = actor + 0x78 / 4;
        r0             = actor[0x78 / 4];
        q              = actor + 0x78 / 4;
        frame[14]      = r0;
        emitter->pos   = r0;
        r0             = q[1];
        frame[15]      = r0;
        emitter->unk_4 = r0;
        r0             = q[2];
        frame[16]      = r0;
        emitter->unk_8 = r0;
    }
    frame[0]            = 0xa000;
    frame[4]            = 0xa000;
    emitter->unk_4      = emitter->unk_4 + 0xa000;
    frame[1]            = 0x1000;
    frame[5]            = 0x1000;
    emitter->spawnTimer = emitter->spawnTimer + 0x1000;
    period              = emitter->spawnPeriod;
    frame[13]           = period;
    if (emitter->spawnTimer < period) {
        return;
    }
    do {
        frame[23]     = 0;
        frame[24]     = 0;
        frame[25]     = 0;
        frame[20 + 0] = 0;
        frame[20 + 1] = 0;
        frame[20 + 2] = 0;
        frame[29]     = 0x199;
        frame[30]     = 0x199;
        frame[31]     = 0x199;
        frame[23]     = 0x199;
        frame[17]     = 0x199;
        frame[24]     = 0x199;
        frame[18]     = 0x199;
        frame[25]     = 0x199;
        r0            = emitter->pos;
        frame[6]      = r0;
        frame[20]     = r0;
        r1            = emitter->unk_4;
        frame[7]      = r1;
        frame[21]     = r1;
        r2            = emitter->unk_8;
        frame[26]     = 0;
        frame[27]     = 0;
        frame[28]     = 0;
        frame[8]      = r2;
        frame[22]     = r2;
        frame[2]      = 0;
        frame[9]      = 0;
        frame[26]     = 0;
        frame[3]      = 0;
        frame[10]     = 0;
        frame[28]     = 0;
        r1            = *(s32 *) (gCamera + 0x10);
        frame[11]     = r1;
        frame[27]     = r1;
        idx           = Random_GetRangeFast(0, emitter->textureCount, r2);
        idx           = idx & 0xff;
        Particle_Spawn((s32 *) &frame[20], (s32 *) &frame[26], (s32 *) &frame[23], *(W *) &emitter->lifetime,
                       emitter->stepFunc, *(u16 *) (((u8 *) emitter) + idx * 2 + 0x24), ((u8 *) emitter), idx);
        period              = emitter->spawnPeriod;
        frame[12]           = period;
        emitter->spawnTimer = emitter->spawnTimer - period;
        period              = emitter->spawnPeriod;
        frame[19 + 0]       = period;
    } while (emitter->spawnTimer >= period);
}
