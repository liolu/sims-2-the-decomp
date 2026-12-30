/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Hotel_SetBuiltTrigger(s32, u8, u8);
extern GameState *gState;

/* Script command 0x48: associates with room p0 the flag p1, which will be set when the room is built. */
void Script_OpSetRoomBuiltFlag(s32 context, void *params) {
    Hotel_SetBuiltTrigger(((s32) gState) + 0x4200, M2C_FIELD(params, u8 *, 0), M2C_FIELD(params, u8 *, 1));
}
