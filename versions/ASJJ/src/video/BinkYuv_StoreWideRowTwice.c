#include "m2c.h"

extern u8 gBinkYuv;
typedef s32 (*FnA)(void *, s32, s32, s32);

/* Writes the converted line twice with doubled width (function at +0x74), for a 2x zoom in both directions. */
s32 BinkYuv_StoreWideRowTwice(void *blit, s32 dst, s32 start, s32 end) {
    s32 result;
    void *self;
    s32 a1;
    s32 a2;
    s32 a3;
    self   = blit;
    a1     = dst;
    a2     = start;
    a3     = end;
    result = ((FnA) (*(void **) ((u8 *) &gBinkYuv + 0x74)))(blit, dst, start, end);
    ((FnA) (*(void **) ((u8 *) &gBinkYuv + 0x74)))(self, a1 + *(s32 *) ((u8 *) self + 0x24), a2, a3);
    return result;
}
