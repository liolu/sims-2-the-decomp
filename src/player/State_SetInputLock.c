#include "m2c.h"

extern s32 *gState;

/* Sets or clears State flag 0x80, which locks the controls; no effect if flag 0x40 is set, unless arg2 forces it. */
s32 State_SetInputLock(s32 arg0, s32 locked, s32 arg2) {
    s32 newFlags;
    s32 lockBit;

    if (arg2 == 0) {
        lockBit = *gState & 0x40;
        if (lockBit != 0) {
            return lockBit;
        }
    }
    newFlags = (*gState & ~0x80) | (locked << 7);
    *gState  = newFlags;
    return newFlags;
}
