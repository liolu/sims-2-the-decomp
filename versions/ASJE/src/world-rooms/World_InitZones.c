/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

M2C_UNK CListManager_CtorStatic();

/* Builds at startup the two empty zone lists of World (+0 and +0x34) and sets flag +0x68 to zero. */
void *World_InitZones(GameWorld *world) {
    CListManager_CtorStatic();
    CListManager_CtorStatic(world->triggerZones);
    world->zonesReady = 0;
    return world;
}
