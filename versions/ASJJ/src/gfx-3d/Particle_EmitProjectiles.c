/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 v;
} W;
extern GameWorld *gWorld;

void Vec3_RotateY(s32 *vec, u8 *a);
u32 Random_GetRangeFast(s32 a, u32 b);
void Particle_Spawn(s32 *a, s32 *b, s32 *c, W d, s32 e, s32 f, u8 *g, s32 h);

/* Emits projectiles in front of actor +0x1D0 while the emitter is active (+0x1D4). */
void Particle_EmitProjectiles(ParticleEmitter *emitter) {
    u8 frame[0x94];
    s32 *ownerPos;
    CActor *hero;
    u32 idx;
    s32 t;
    s32 period;
    s32 zero;
    s32 one;

    if (emitter->active == 0) {
        return;
    }
    hero = gWorld->player;
    if (emitter->followed == 0) {
        return;
    }
    zero                    = 0;
    *(s32 *) (frame + 0x54) = zero;
    *(s32 *) (frame + 0x58) = zero;
    *(s32 *) (frame + 0x5C) = 0x3000;
    Vec3_RotateY((s32 *) (frame + 0x54), (u8 *) &hero->rot.y);

    one                     = 0x1000;
    ownerPos                = (s32 *) emitter->followed + 0x1E;
    t                       = ownerPos[0];
    *(s32 *) (frame + 0x30) = t;
    emitter->pos            = t;
    t                       = ownerPos[1];
    *(s32 *) (frame + 0x34) = t;
    emitter->unk_4          = t;
    t                       = ownerPos[2];
    *(s32 *) (frame + 0x38) = t;
    emitter->unk_8          = t;
    t                       = *(s32 *) (frame + 0x54);
    *(s32 *) (frame + 0x3C) = t;
    emitter->pos            = emitter->pos + t;
    t                       = *(s32 *) (frame + 0x58);
    *(s32 *) (frame + 0x40) = t;
    emitter->unk_4          = emitter->unk_4 + t;
    t                       = *(s32 *) (frame + 0x5C);
    *(s32 *) (frame + 0x44) = t;
    emitter->unk_8          = emitter->unk_8 + t;
    *(s32 *) (frame + 0x00) = one;
    *(s32 *) (frame + 0x0C) = one;
    emitter->spawnTimer     = emitter->spawnTimer + 0x1000;
    period                  = emitter->spawnPeriod;
    *(s32 *) (frame + 0x2C) = period;
    if (emitter->spawnTimer < period) {
        return;
    }
    do {
        *(s32 *) (frame + 0x60) = zero;
        *(s32 *) (frame + 0x64) = zero;
        *(s32 *) (frame + 0x68) = zero;
        *(s32 *) (frame + 0x6C) = zero;
        *(s32 *) (frame + 0x70) = zero;
        *(s32 *) (frame + 0x74) = zero;
        t                       = emitter->unk_38;
        *(s32 *) (frame + 0x84) = t;
        *(s32 *) (frame + 0x88) = one;
        *(s32 *) (frame + 0x8C) = t;
        *(s32 *) (frame + 0x6C) = t;
        *(s32 *) (frame + 0x48) = one;
        *(s32 *) (frame + 0x70) = one;
        *(s32 *) (frame + 0x4C) = t;
        *(s32 *) (frame + 0x74) = t;
        t                       = emitter->pos;
        *(s32 *) (frame + 0x10) = t;
        *(s32 *) (frame + 0x60) = t;
        t                       = emitter->unk_4;
        *(s32 *) (frame + 0x14) = t;
        *(s32 *) (frame + 0x64) = t;
        t                       = emitter->unk_8;
        *(s32 *) (frame + 0x78) = zero;
        *(s32 *) (frame + 0x18) = t;
        *(s32 *) (frame + 0x68) = t;
        *(s32 *) (frame + 0x7C) = zero;
        *(s32 *) (frame + 0x80) = zero;
        *(s32 *) (frame + 0x04) = zero;
        *(s32 *) (frame + 0x1C) = zero;
        *(s32 *) (frame + 0x78) = zero;
        t                       = hero->rot.y;
        *(s32 *) (frame + 0x20) = t;
        *(s32 *) (frame + 0x7C) = t;
        *(s32 *) (frame + 0x08) = zero;
        *(s32 *) (frame + 0x24) = zero;
        *(s32 *) (frame + 0x80) = zero;
        idx                     = Random_GetRangeFast(0, emitter->textureCount) & 0xFF;
        Particle_Spawn((s32 *) (frame + 0x60), (s32 *) (frame + 0x78), (s32 *) (frame + 0x6C), *(W *) &emitter->lifetime,
                       *(s32 *) (((u8 *) emitter) + 0x28), *(u16 *) (((u8 *) emitter) + idx * 2 + 0x24), ((u8 *) emitter),
                       idx);
        period                  = emitter->spawnPeriod;
        *(s32 *) (frame + 0x28) = period;
        emitter->spawnTimer     = emitter->spawnTimer - period;
        period                  = emitter->spawnPeriod;
        *(s32 *) (frame + 0x50) = period;
    } while (emitter->spawnTimer >= period);
}
