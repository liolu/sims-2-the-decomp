/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Hotel_SetRoomUnlocked(s32, u8, M2C_UNK);
extern GameState *gState;

/* Script command 0x47: sets the bit of room p0 at State+0x4410, probably room available for construction. */
void Script_OpUnlockRoom(s32 context, u8 *params) {
    Hotel_SetRoomUnlocked(((s32) gState) + 0x4200, *params, 1);
}
