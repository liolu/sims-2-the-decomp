/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct {
    u8 pad[0x40];
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    s32 f50;
    s32 f54;
} Ctx;

extern Ctx gBinkYuv;

s32 BinkYuv_StorePixelFormat(s32, s32, s32, s32, s32, s32, s32, s32);

/* Sets the output pixel format (shifts and bit counts), then prepares the dithering values of each component. */
void BinkYuv_SetPixelFormat(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    if (BinkYuv_StorePixelFormat(a0, a1, a2, a3, a4, a5, a6, a7) == 0) {
        return;
    }
    gBinkYuv.f40 = ((1 << a5) >> 1) << 16;
    gBinkYuv.f48 = ((1 << a6) >> 1) << 16;
    gBinkYuv.f50 = ((1 << a7) >> 1) << 16;
    gBinkYuv.f44 = ((1 << a5) >> 2) | ((((1 << a5) * 3) >> 2) << 16);
    gBinkYuv.f4c = ((1 << a6) >> 2) | ((((1 << a6) * 3) >> 2) << 16);
    gBinkYuv.f54 = ((1 << a7) >> 2) | ((((1 << a7) * 3) >> 2) << 16);
}
