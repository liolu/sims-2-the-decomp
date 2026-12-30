/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func0209B6FCObj {
    u8 unk_00[0x68];
    u8 unk_68;
} Func0209B6FCObj;

void World_DestroyZones(M2C_UNK);

/* Empties the old room's zones if needed, then sets flag +0x68: the lists are ready for the new room. */
void World_ResetZones(s32 world) {
    Func0209B6FCObj *obj = (Func0209B6FCObj *) world;

    if (obj->unk_68 != 0) {
        World_DestroyZones(world);
    }
    obj->unk_68 = 1;
}
