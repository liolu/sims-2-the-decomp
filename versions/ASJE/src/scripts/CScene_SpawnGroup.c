#include "classes.h"
#include "m2c.h"

M2C_UNK ScriptSet_SpawnGroup(s32);

/* Spawns element group arg1 of the current script set of the room. */
void CScene_SpawnGroup(CScene *self) {
    ScriptSet_SpawnGroup(M2C_FIELD((void *) self->scripts, s32 *, 4) + 0x24);
}
