/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Set(u8 *, M2C_UNK, M2C_UNK);
M2C_UNK ArcadeCopter_Draw();
M2C_UNK ArcadeCopter_UpdateDrop();
M2C_UNK ArcadeCopter_UpdateHelicopter();
M2C_UNK ModelRes_LoadTextureData(s32, M2C_UNK, s32 *, M2C_UNK, s32);
extern s32 *data_0213f7dc;
extern s32 *gArcadeCopter;
extern u8 *gArcadeCopterImage;

/* One Copter machine frame: controls, game logic, 8-bit drawing, then conversion to 2 bits per pixel and upload to
 * texture 1 of the machine. */
void ArcadeCopter_Update(void) {
    u8 *src;
    s32 *dst;
    s32 wordIndex;
    s32 packed;
    s32 pixelCount;
    s32 bitShift;
    u8 b;

    Mem_Set(gArcadeCopterImage, 0, 0x4000);
    ArcadeCopter_UpdateHelicopter();
    ArcadeCopter_UpdateDrop();
    ArcadeCopter_Draw();
    src       = gArcadeCopterImage;
    dst       = data_0213f7dc;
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
    ModelRes_LoadTextureData(*gArcadeCopter + 0x1A4, 1, data_0213f7dc, 0x1000, 0);
}
