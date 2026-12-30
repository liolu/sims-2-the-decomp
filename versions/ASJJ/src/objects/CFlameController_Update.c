/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 gParticleEffects;
extern u8 gState;
extern s32 Particle_FindEffect(s32, s32);
extern void Particle_StartEffect(s32, s32, void *, s32);
extern void Fire_RemoveFlame(void *);

/* When the flame is hit (actor +0x148 = 1), shrinks it over 100 frames, decreases the fire counter at
 * State+0x4628, then removes the actor. */
void CFlameController_Update(void *self) {
    s32 scratch[0x14];
    CFlameController *flame;
    CActor *owner;
    s32 newScale;
    s32 changed;
    s32 effectState;

    ((u8 *) flame) = (u8 *) self;
    if (*(s8 *) &flame->actor->unk_148 == 1 && flame->extinguishTimer == -1) {
        effectState = Particle_FindEffect(*(s32 *) &gParticleEffects, 1);
        if (effectState == 2) {
            scratch[0] = (s32) flame->actor;
            scratch[1] = 0x64;
            Particle_StartEffect(*(s32 *) &gParticleEffects, 1, (void *) scratch, 0x64);
        }
        Fire_RemoveFlame(*(u8 **) &gState + 0x4628);
        flame->extinguishTimer = 0x64;
    }
    if (flame->extinguishTimer == -1) {
        return;
    }
    flame->extinguishTimer = flame->extinguishTimer - 1;
    scratch[2]             = 0x28;
    scratch[4]             = 0x28;
    flame->flameScale      = flame->flameScale - 0x28;
    owner                  = flame->actor;
    newScale               = flame->flameScale;
    scratch[15]            = newScale;
    scratch[8]             = newScale;
    scratch[7]             = newScale;
    scratch[6]             = newScale;
    scratch[16]            = newScale;
    scratch[17]            = newScale;
    scratch[18]            = newScale;
    if (newScale != (scratch[9] = owner->scale.x) || newScale != (scratch[10] = owner->scale.y) ||
        newScale != (scratch[11] = owner->scale.z)) {
        changed = 1;
    } else {
        changed = 0;
    }
    if (changed != 0) {
        scratch[12]           = scratch[16];
        owner->scale.x        = scratch[12];
        scratch[13]           = scratch[17];
        owner->scale.y        = scratch[13];
        scratch[14]           = scratch[18];
        owner->scale.z        = scratch[14];
        owner->transformDirty = 1;
    }
    if (flame->extinguishTimer != 0) {
        return;
    }
    owner                  = flame->actor;
    owner->flags           = (u32) owner->flags | 0x82;
    scratch[3]             = 0x1000;
    scratch[5]             = 0x1000;
    flame->flameScale      = 0x1000;
    flame->extinguishTimer = -1;
    flame->finished        = 1;
}
