#include "m2c.h"

/* Makes room room available or not for construction (hotel bits +0x210, that is State+0x4410). */
void Hotel_SetRoomUnlocked(s32 arg0, s32 room, s32 unlocked) {
    s32 bit;
    void *p;
    bit                        = room & 0x1F;
    p                          = arg0 + ((room >> 5) * 4);
    M2C_FIELD(p, s32 *, 0x210) = (s32) ((~(1 << bit) & M2C_FIELD(p, s32 *, 0x210)) | (unlocked << bit));
}
