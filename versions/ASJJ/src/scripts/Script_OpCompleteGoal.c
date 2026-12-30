/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Goal_Complete(s32, u8, u8);
extern GameState *gState;

/* Script command 0x22: marks goal p0 as completed; p1 = script run when the message closes. */
void Script_OpCompleteGoal(s32 context, void *params) {
    Goal_Complete(((s32) gState) + 0x2f80, M2C_FIELD(params, u8 *, 0), M2C_FIELD(params, u8 *, 1));
}
