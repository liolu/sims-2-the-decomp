#include "m2c.h"

extern s32 gWmArm9Buf;

/* Library function: stores the callback of a wireless command in the table. */
void WMi_SetCallbackTable(s32 apiId, s32 callback) {
    M2C_FIELD((gWmArm9Buf + (apiId * 4)), s32 *, 0x18) = callback;
}
