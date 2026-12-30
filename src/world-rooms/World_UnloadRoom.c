/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK ActorList_DestroyAll(s32);
M2C_UNK Particle_Shutdown();
M2C_UNK Light_DestroyAll();
M2C_UNK Waypoint_Clear(void *);
M2C_UNK State_SetFlag(s32, M2C_UNK, M2C_UNK);
M2C_UNK Particle_DestroyEffects(s32);
M2C_UNK World_DestroyZones(void *);
M2C_UNK Render3D_ResetVramTransfers(s32);
extern s32 gState;
extern s32 gParticleEffects;
extern s32 gRenderer;
extern s32 gScreen;
extern M2C_UNK gActorLists;

/* Unloads the room: scenery, actors, lights, effects and zones, then sets the room number to 0x21 (none). */
void World_UnloadRoom(GameWorld *world) {
    void **scene;

    if (world->roomLoaded != 0) {
        Render3D_ResetVramTransfers(gRenderer);
        Waypoint_Clear((u8 *) world + 0x6C);
        scene = (void **) world->scene;
        if (scene != NULL) {
            if (scene != NULL) {
                M2C_FIELD(*scene, M2C_UNK(**)(), 4)(scene);
            }
            world->scene = NULL;
        }
        ActorList_DestroyAll((gScreen * 0x34) + (s32) &gActorLists);
        world->player = 0;
        Light_DestroyAll();
        Particle_DestroyEffects(gParticleEffects);
        Particle_Shutdown();
        World_DestroyZones(world);
        State_SetFlag(gState, 0x56, 0);
        world->roomLoaded = 0U;
    }
    world->roomId = 0x21;
}
