/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Goal_Unlock(s32, u8, u8);
extern GameState *gState;

/* Script command 0x21: unlocks goal p0, shows text 0x990 and keeps p1 as the script run on close. */
void Script_OpUnlockGoal(s32 context, void *params) {
    Goal_Unlock(((s32) gState) + 0x2f80, M2C_FIELD(params, u8 *, 0), M2C_FIELD(params, u8 *, 1));
}
