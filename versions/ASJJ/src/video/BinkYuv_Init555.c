/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"
M2C_UNK BinkYuv_SetScaleMode(s32);
M2C_UNK BinkYuv_SetPixelFormat(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, s32, s32);
extern u8 gBinkYuv;
extern M2C_UNK BinkYuv_StoreRowDouble16;
extern M2C_UNK BinkYuv_StoreRow16;
extern M2C_UNK BinkYuv_ConvertRow555;

/* Selects the conversion to DS 15-bit pixels without alpha (formats 8 and 9). Returns 1 if the format fits, else
 * 0. */
s32 BinkYuv_Init555(s32 flags) {
    s32 t;
    t = flags & 0xF;
    switch (t) {
        case 8:
        case 9:
            BinkYuv_SetPixelFormat(0xF, 0xA, 5, 0, 7, 3, 3, 3);
            break;
        default:
            return 0;
    }
    *(s32 *) (&gBinkYuv + 0x80)   = 2;
    *(void **) (&gBinkYuv + 0x70) = &BinkYuv_StoreRow16;
    *(void **) (&gBinkYuv + 0x74) = &BinkYuv_StoreRowDouble16;
    *(s32 *) (&gBinkYuv + 0x88)   = 0;
    *(s32 *) (&gBinkYuv + 0x84)   = 1;
    *(void **) (&gBinkYuv + 0x78) = &BinkYuv_ConvertRow555;
    BinkYuv_SetScaleMode(flags & 0x70000000);
    return 1;
}
