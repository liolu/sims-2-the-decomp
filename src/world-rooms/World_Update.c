/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Particle_UpdateEffects(s32);
M2C_UNK CScene_UpdateWallFades();
M2C_UNK RoomLight_Update(void *);
M2C_UNK World_CheckTriggerZones(void *, s32);
extern CPopupManager *gGame;
extern s32 gParticleEffects;

/* Room update: fading walls, effects, lighting by time of day and exit zones if no menu is pending. */
void World_Update(GameWorld *world) {
    if ((s32) world->scene == 0) {
        return;
    }
    CScene_UpdateWallFades();
    Particle_UpdateEffects(gParticleEffects);
    RoomLight_Update(world->light);
    if (M2C_FIELD(gGame, s32 *, 0xDF0) != 0x32) {
        return;
    }
    World_CheckTriggerZones(world, (s32) world->player);
}
