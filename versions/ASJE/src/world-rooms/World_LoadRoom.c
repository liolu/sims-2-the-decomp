/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

void *CListManager_GetHead(s32);
s32 Mem_New(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Particle_ResetEffects(s32);
M2C_UNK Particle_StartEffect(s32, M2C_UNK, void **);
s32 CScene_Ctor(s32, s32);
M2C_UNK RoomLight_Load(void *, s32);
s32 World_CreatePlayer(void *);
M2C_UNK World_SpawnRoomObjects(void *);
M2C_UNK World_ResetZones();
M2C_UNK Treasure_CollectCells(s32);
M2C_UNK Treasure_Scatter(s32);
M2C_UNK Treasure_Clear(s32);

extern s32 gState;
extern s32 gParticleEffects;
extern s32 gScreen;
extern M2C_UNK gActorLists;

/* Loads room room: scenery (+0xFC), furniture, player (+0xF8), effects and lighting; also prepares the desert for
 * room 9. */
void World_LoadRoom(GameWorld *world, s32 room) {
    void *effectArgs[3];
    s32 treasure;
    s32 scene;
    void *node;
    void *actor;

    World_ResetZones();
    if (world->roomLoaded != 0) {
        return;
    }
    world->roomId = room;
    scene         = Mem_New(0x40, 0, 4);
    if (scene != 0) {
        scene = CScene_Ctor(scene, world->roomId);
    }
    M2C_FIELD(((void *) world), s32 *, 0xFC) = scene;
    World_SpawnRoomObjects(world);
    M2C_FIELD(((void *) world), s32 *, 0xF8) = World_CreatePlayer(((void *) world));
    Particle_ResetEffects(gParticleEffects);
    node = CListManager_GetHead((gScreen * 0x34) + (s32) &gActorLists);
    if (node != NULL) {
    loop_5:
        actor = M2C_FIELD(node, void **, 0);
        if ((M2C_FIELD(actor, u16 *, 0xC) != 0xB) || (M2C_FIELD(actor, u16 *, 0xA) != 0xFA)) {
            node = M2C_FIELD(node, void **, 4);
            if (node == NULL) {
                goto block_8;
            }
            goto loop_5;
        }
    } else {
    block_8:
        actor = NULL;
    }
    effectArgs[0] = actor;
    Particle_StartEffect(gParticleEffects, 3, effectArgs);
    RoomLight_Load(world->light, room);
    if (room == 9) {
        treasure = gState + 0x31C8;
        Treasure_CollectCells(treasure);
        Treasure_Clear(treasure);
        Treasure_Scatter(treasure);
    }
    world->roomLoaded = 1U;
}
