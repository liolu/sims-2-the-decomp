#include "m2c.h"

/* Returns 1 if goal goal is unlocked (bit 1 of byte goalData+1+goal, goalData = State+0x2F80). */
s32 Goal_IsUnlocked(s32 goalData, s32 goal) {
    if ((M2C_FIELD((goalData + goal), u8 *, 1) & 1) == 1) {
        return 1;
    }
    return 0;
}
