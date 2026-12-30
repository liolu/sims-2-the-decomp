/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Screen_PopCurrent();
M2C_UNK Screen_PushCurrent(M2C_UNK);
M2C_UNK Fire_AddToRoom(s32, M2C_UNK);
extern s32 gState;

/* Call from a flirty guest (text 0x8F9): locked in, they set the freezer on fire; adds 5 flames to room 10
 * (State+0x4620). */
void GuestEvent_FreezerFireFlirty(void) {
    Screen_PushCurrent(0);
    Fire_AddToRoom(gState + 0x4620, 0xA);
    Fire_AddToRoom(gState + 0x4620, 0xA);
    Fire_AddToRoom(gState + 0x4620, 0xA);
    Fire_AddToRoom(gState + 0x4620, 0xA);
    Fire_AddToRoom(gState + 0x4620, 0xA);
    Screen_PopCurrent();
}
