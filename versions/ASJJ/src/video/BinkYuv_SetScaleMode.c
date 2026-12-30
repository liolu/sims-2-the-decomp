/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern M2C_UNK gBinkYuv;
extern M2C_UNK BinkYuv_ConvertTwice;
extern M2C_UNK BinkYuv_StoreRowTwice;
extern M2C_UNK BinkYuv_StoreWideRowTwice;

/* Selects the copy functions for the requested scaling (scaleMode): doubled width, doubled height, or both. */
void BinkYuv_SetScaleMode(s32 scaleMode) {
    if ((scaleMode == 0x50000000) || (scaleMode == 0x40000000) || (scaleMode == 0x30000000)) {
        M2C_FIELD(&gBinkYuv, s32 *, 0x8C)      = (s32) (M2C_FIELD(&gBinkYuv, s32 *, 0x80) * 2);
        M2C_FIELD(&gBinkYuv, M2C_UNK **, 0x70) = (M2C_UNK *) M2C_FIELD(&gBinkYuv, M2C_UNK **, 0x74);
        M2C_FIELD(&gBinkYuv, s32 *, 0x88)      = 1;
    } else {
        M2C_FIELD(&gBinkYuv, s32 *, 0x8C) = (s32) M2C_FIELD(&gBinkYuv, s32 *, 0x80);
    }
    if (scaleMode == 0x40000000) {
        M2C_FIELD(&gBinkYuv, M2C_UNK **, 0x70) = &BinkYuv_StoreWideRowTwice;
    }
    if (scaleMode == 0x10000000) {
        if (M2C_FIELD(&gBinkYuv, s32 *, 0x88) == 0) {
            M2C_FIELD(&gBinkYuv, M2C_UNK **, 0x6C) = &BinkYuv_ConvertTwice;
            return;
        }
        M2C_FIELD(&gBinkYuv, M2C_UNK **, 0x6C) = (M2C_UNK *) M2C_FIELD(&gBinkYuv, M2C_UNK **, 0x78);
        M2C_FIELD(&gBinkYuv, M2C_UNK **, 0x7C) = (M2C_UNK *) M2C_FIELD(&gBinkYuv, M2C_UNK **, 0x70);
        M2C_FIELD(&gBinkYuv, M2C_UNK **, 0x70) = &BinkYuv_StoreRowTwice;
        return;
    }
    M2C_FIELD(&gBinkYuv, M2C_UNK **, 0x6C) = (M2C_UNK *) M2C_FIELD(&gBinkYuv, M2C_UNK **, 0x78);
}
