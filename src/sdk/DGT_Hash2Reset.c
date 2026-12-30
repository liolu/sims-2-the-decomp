#include "m2c.h"

/* Library function: initializes a SHA-1 hash context. */
s32 DGT_Hash2Reset(void *context) {
    if (context == NULL) {
        return 1;
    }
    M2C_FIELD(context, s32 *, 0x14) = 0;
    M2C_FIELD(context, s32 *, 0x18) = 0;
    M2C_FIELD(context, s32 *, 0x1C) = 0;
    M2C_FIELD(context, s32 *, 0)    = 0x67452301;
    M2C_FIELD(context, s32 *, 4)    = 0xEFCDAB89;
    M2C_FIELD(context, s32 *, 8)    = 0x98BADCFE;
    M2C_FIELD(context, s32 *, 0xC)  = 0x10325476;
    M2C_FIELD(context, s32 *, 0x10) = 0xC3D2E1F0;
    M2C_FIELD(context, s32 *, 0x60) = 0;
    M2C_FIELD(context, s32 *, 0x64) = 0;
    return 0;
}
