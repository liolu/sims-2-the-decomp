#include "m2c.h"

/* Returns 1 if goal goal is completed (bit 2 of byte goalData+1+goal, goalData = State+0x2F80). */
s32 Goal_IsCompleted(s32 goalData, s32 goal) {
    if ((M2C_FIELD((goalData + goal), u8 *, 1) & 2) == 2) {
        return 1;
    }
    return 0;
}
