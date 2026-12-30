/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK ScriptSet_RunScript(s32, u8);
M2C_UNK Pocket_AddItem(void *, u8);
extern GameState *gState;

/* Script command 0x38: gives item p0 then runs script p1; if the six pockets are full, runs script p2. */
void Script_OpGivePocketItem(void *context, void *params) {
    u8 scriptId;

    scriptId = M2C_FIELD(params, u8 *, 1);
    if (gState->pocketCount >= 6) {
        scriptId = M2C_FIELD(params, u8 *, 2);
    } else {
        Pocket_AddItem(gState->player, M2C_FIELD(params, u8 *, 0));
    }
    ScriptSet_RunScript(M2C_FIELD(context, s32 *, 4) + 0x24, scriptId);
}
