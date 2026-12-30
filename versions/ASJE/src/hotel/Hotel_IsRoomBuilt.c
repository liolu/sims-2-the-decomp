/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Returns 1 if room room is built (hotel bits +0x218, that is State+0x4410). */
s32 Hotel_IsRoomBuilt(s32 arg0, s32 room) {
    s32 result;

    result = 1;
    if (!((1 << (room & 0x1F)) & M2C_FIELD((arg0 + ((room >> 5) * 4)), s32 *, 0x218))) {
        result = 0;
    }
    return result;
}
