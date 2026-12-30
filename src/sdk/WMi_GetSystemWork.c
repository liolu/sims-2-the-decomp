#include "m2c.h"

extern s32 gWmArm9Buf;

/* Library function: returns the work area of the wireless system. */
s32 WMi_GetSystemWork(void) {
    return gWmArm9Buf;
}
