#include "m2c.h"

M2C_UNK Hotel_IsRoomBuilt(s32);

/* Returns 1 if room arg1 is built in the hotel (bits of State+0x4418). */
void State_IsRoomBuilt(s32 state) {
    Hotel_IsRoomBuilt(state + 0x4200);
}
