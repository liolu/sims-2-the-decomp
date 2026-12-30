/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Returns 1 if room room is available for construction (hotel bits +0x210, that is State+0x4408). */
s32 Hotel_IsRoomUnlocked(s32 arg0, s32 room) {
    s32 result;

    result = 1;
    if (!((1 << (room & 0x1F)) & M2C_FIELD((arg0 + ((room >> 5) * 4)), s32 *, 0x210))) {
        result = 0;
    }
    return result;
}
