/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Fire_AddToRoom(s32, u8);
extern s32 gState;

/* Script command 0x3A: adds one flame (10 at most) to the counter of room p0 at State+0x4624 and spawns object
 * 0x104 there if it is the current room. */
void Script_OpAddRoomFire(s32 context, u8 *params) {
    Fire_AddToRoom(gState + 0x4620, *params);
}
