#include "m2c.h"

s32 RADTimerRead();

/* Starts the video synchronisation clock (+0x268) and the reference frame (+0x26C) if it is not running yet. */
void Bink_StartSyncTimer(void *bink) {
    if (M2C_FIELD(bink, s32 *, 0x268) != 0) {
        return;
    }
    M2C_FIELD(bink, s32 *, 0x268) = RADTimerRead();
    M2C_FIELD(bink, s32 *, 0x26C) = (s32) (M2C_FIELD(bink, s32 *, 0x258) - 1);
    M2C_FIELD(bink, s32 *, 0x330) = 0;
}
