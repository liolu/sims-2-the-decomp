/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 World_SpawnFromRecord[];
extern u8 Waypoint_AddFromRecord[];

const u32 gLanguageFiles[3] = {0x007B007B, 0x0E090DA8, 0x1DAF1058};
const u32 data_0211e7e0[12] = {0x00000000,
                               (u32) &World_SpawnFromRecord,
                               (u32) &World_SpawnFromRecord,
                               (u32) &World_SpawnFromRecord,
                               (u32) &World_SpawnFromRecord,
                               (u32) &World_SpawnFromRecord,
                               0x00000000,
                               (u32) &World_SpawnFromRecord,
                               (u32) &World_SpawnFromRecord,
                               (u32) &Waypoint_AddFromRecord,
                               (u32) &World_SpawnFromRecord,
                               (u32) &World_SpawnFromRecord};
