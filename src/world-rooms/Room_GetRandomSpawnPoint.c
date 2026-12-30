/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

M2C_UNK Random_GetRange(M2C_UNK, M2C_UNK);
void Zone_GetRandomPoint(M2C_UNK, M2C_UNK);
M2C_UNK World_GetZoneCount(M2C_UNK, M2C_UNK);
M2C_UNK World_GetZone(M2C_UNK, M2C_UNK, M2C_UNK);

extern s32 gWorld;

/* Writes to outPos a random position in one of the type 0 zones of the current room. */
void Room_GetRandomSpawnPoint(s32 outPos) {
    s32 zoneCount;

    zoneCount = World_GetZoneCount(gWorld, 0);
    if (zoneCount <= 0) {
        return;
    }
    Zone_GetRandomPoint(World_GetZone(gWorld, 0, (s32) (u8) Random_GetRange(0, (s32) (u8) (zoneCount - 1))), outPos);
}
