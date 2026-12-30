/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct {
    u8 pad[0x70];
    void *f70;
    void *f74;
    void *f78;
    u8 pad2[0x80 - 0x7c];
    s32 f80;
    s32 f84;
    s32 f88;
} Ctx;

extern Ctx gBinkYuv;

void BinkYuv_SetPixelFormat(s32, s32, s32, s32, s32, s32, s32, s32);
void BinkYuv_SetScaleMode(u32);
void BinkYuv_StoreRow16(void);
void BinkYuv_StoreRowDouble16(void);
void BinkYuv_ConvertRow5551Alpha(void);

/* Selects the conversion to DS 15-bit pixels with an alpha bit (format 8) if the video has an alpha plane
 * (hasAlpha). Returns 1 if the format fits. */
s32 BinkYuv_Init5551Alpha(u32 flags, s32 hasAlpha) {
    if (hasAlpha == 0) {
        return 0;
    }
    if ((flags & 0xF) == 8) {
        BinkYuv_SetPixelFormat(0xF, 10, 5, 0, 7, 3, 3, 3);
    } else {
        return 0;
    }
    gBinkYuv.f80 = 2;
    gBinkYuv.f70 = (void *) BinkYuv_StoreRow16;
    gBinkYuv.f74 = (void *) BinkYuv_StoreRowDouble16;
    gBinkYuv.f88 = 0;
    gBinkYuv.f84 = 1;
    gBinkYuv.f78 = (void *) BinkYuv_ConvertRow5551Alpha;
    BinkYuv_SetScaleMode(flags & 0x70000000);
    return 1;
}
