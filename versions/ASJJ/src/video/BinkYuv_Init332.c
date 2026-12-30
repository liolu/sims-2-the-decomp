/* compiler: 1.2/sp2p3 -nointerworking */
typedef unsigned char u8;
typedef int s32;
extern void BinkYuv_SetPixelFormat(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 BinkYuv_SetScaleMode(s32);
extern u8 gBinkYuv;
extern void BinkYuv_StoreRow8(void);
extern void BinkYuv_StoreRowDouble8(void);
extern void BinkYuv_ConvertRow332(void);

/* Selects the conversion to 8-bit pixels (3 bits red, 3 green, 2 blue, format 0). Returns 1 if the format fits,
 * else 0. */
s32 BinkYuv_Init332(s32 flags) {
    s32 one;

    if (!(flags & 0xF)) {
        BinkYuv_SetPixelFormat(0, 0, 3, 6, 0, 5, 5, 6);
    } else {
        return 0;
    }
    one                           = 1;
    *(s32 *) (&gBinkYuv + 0x80)   = one;
    *(void **) (&gBinkYuv + 0x70) = (void *) BinkYuv_StoreRow8;
    *(void **) (&gBinkYuv + 0x74) = (void *) BinkYuv_StoreRowDouble8;
    *(s32 *) (&gBinkYuv + 0x88)   = 0;
    *(s32 *) (&gBinkYuv + 0x84)   = 0;
    *(void **) (&gBinkYuv + 0x78) = (void *) BinkYuv_ConvertRow332;
    BinkYuv_SetScaleMode(flags & 0x70000000);
    return one;
}
