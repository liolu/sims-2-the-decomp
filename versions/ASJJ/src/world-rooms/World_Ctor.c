/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
void *World_InitZones(void *);
void Mem_Set(void *, s32, s32);
void RoomLight_Ctor(void *);
void *Mem_New(s32, s32, s32);
void *Particle_EffectsCtor(void *);
extern u8 *gWorld;
extern void *gParticleEffects;

/* World constructor: no room (0x21), no player, then registers the object in gWorld and creates the
 * gParticleEffects effects. */
u8 *World_Ctor(GameWorld *world) {
    void *effects;
    World_InitZones(world);
    world->unk_EC = 0;
    Mem_Set((u8 *) world + 0x6c, 0, 0x80);
    world->roomLoaded = 0;
    world->roomId     = 0x21;
    world->player     = 0;
    world->scene      = 0;
    RoomLight_Ctor(world->light);
    gWorld  = ((u8 *) world);
    effects = Mem_New(8, 3, 4);
    if (effects != NULL) {
        effects = Particle_EffectsCtor(effects);
    }
    gParticleEffects = effects;
    return ((u8 *) world);
}
