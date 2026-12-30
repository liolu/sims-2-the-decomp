/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void World_DestroyZones(M2C_UNK);

/* Empties the old room's zones if needed, then sets flag +0x68: the lists are ready for the new room. */
void World_ResetZones(s32 world) {
    if (M2C_FIELD(world, u8 *, 0x68) != 0) {
        World_DestroyZones(world);
    }
    M2C_FIELD(world, u8 *, 0x68) = 1U;
}
