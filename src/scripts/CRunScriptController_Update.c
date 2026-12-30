/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CScene_SpawnGroup(s32, u8);
M2C_UNK CScene_RunScript(s32, u8);
extern GameWorld *gWorld;

/* Spawns actor group +0x28, then runs script +0x29 of the current room, and finishes. */
void CRunScriptController_Update(CRunScriptController *self) {
    CScene_SpawnGroup((s32) gWorld->scene, self->groupId);
    CScene_RunScript((s32) gWorld->scene, self->scriptId);
    self->finished = 1;
}
