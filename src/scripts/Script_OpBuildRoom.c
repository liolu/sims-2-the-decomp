/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Hotel_SetRoomBuilt(s32, u8, M2C_UNK);
extern GameState *gState;

/* Script command 0x4A: marks room p0 as built in the hotel (bits at State+0x4410) and raises the associated flag. */
void Script_OpBuildRoom(s32 context, u8 *params) {
    Hotel_SetRoomBuilt(((s32) gState) + 0x41F8, *params, 1);
}
