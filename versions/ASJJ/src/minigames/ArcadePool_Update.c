/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Set(u8 *, M2C_UNK, M2C_UNK);
M2C_UNK ArcadePool_Draw();
M2C_UNK ArcadePool_UpdateState();
M2C_UNK ArcadePool_UpdateMovement();
M2C_UNK ModelRes_LoadTextureData(s32, M2C_UNK, s32 *, M2C_UNK, s32);
extern s32 *data_0213e208;
extern s32 *gArcadePool;
extern u8 *data_0213e204;

/* One Deluxe Pool frame: controls, state and score, 8-bit drawing, then conversion to 2 bits per pixel and upload
 * to texture 1 of the machine. */
void ArcadePool_Update(void) {
    u8 *src;
    s32 *dst;
    s32 wordIndex;
    s32 packed;
    s32 pixelCount;
    s32 bitShift;
    u8 b;

    Mem_Set(data_0213e204, 0, 0x4000);
    ArcadePool_UpdateMovement();
    ArcadePool_UpdateState();
    ArcadePool_Draw();
    src       = data_0213e204;
    dst       = data_0213e208;
    wordIndex = 0;
    do {
        packed     = 0;
        pixelCount = 0;
        bitShift   = 0;
        do {
            b = *src;
            src += 1;
            pixelCount += 1;
            packed |= b << bitShift;
            bitShift += 2;
        } while (pixelCount < 0x10);
        wordIndex += 1;
        *dst = packed;
        dst += 1;
    } while (wordIndex < 0x400);
    ModelRes_LoadTextureData(*gArcadePool + 0x1A4, 1, data_0213e208, 0x1000, 0);
}
