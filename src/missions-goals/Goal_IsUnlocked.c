#include "m2c.h"

typedef struct Func02077A48Obj {
    s8 unk_00;
    u8 unk_01[0x22];
} Func02077A48Obj;

/* Returns 1 if goal goal is unlocked (bit 1 of byte goalData+1+goal, goalData = State+0x2F78). */
s32 Goal_IsUnlocked(s32 goalData, s32 goal) {
    Func02077A48Obj *self = (Func02077A48Obj *) goalData;

    if ((self->unk_01[goal] & 1) == 1) {
        return 1;
    }
    return 0;
}
