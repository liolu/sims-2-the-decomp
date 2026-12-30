#include "m2c.h"

typedef struct Func02077A2CObj {
    s8 unk_00;
    u8 unk_01[0x22];
} Func02077A2CObj;

/* Returns 1 if goal goal is completed (bit 2 of byte goalData+1+goal, goalData = State+0x2F78). */
s32 Goal_IsCompleted(s32 goalData, s32 goal) {
    Func02077A2CObj *self = (Func02077A2CObj *) goalData;

    if ((self->unk_01[goal] & 2) == 2) {
        return 1;
    }
    return 0;
}
