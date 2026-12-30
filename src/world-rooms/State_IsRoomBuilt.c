/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Hotel_IsRoomBuilt(s32, M2C_UNK);

/* Returns 1 if room room is built in the hotel (bits of State+0x4410). */
void State_IsRoomBuilt(s32 state, s32 room) {
    Hotel_IsRoomBuilt(state + 0x41F8, room);
}
