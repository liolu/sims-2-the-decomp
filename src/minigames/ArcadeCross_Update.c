/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Set(s32, M2C_UNK, M2C_UNK);
M2C_UNK ArcadeCross_DrawSprite(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);
M2C_UNK ModelRes_LoadTextureData(s32, M2C_UNK, s32, M2C_UNK, s32);
extern M2C_UNK data_02124b14;
extern s32 data_0213e6c4;
extern s32 *data_0213e6c8;

/* Arcade mode 9, no gameplay: clears the screen, draws the fixed pattern of two crosses and uploads it to texture
 * 1. */
void ArcadeCross_Update(void) {
    Mem_Set(data_0213e6c4, 0, 0x1000);
    ArcadeCross_DrawSprite(0x19, 0x32, &data_02124b14, 1);
    ModelRes_LoadTextureData(*data_0213e6c8 + 0x1A4, 1, data_0213e6c4, 0x1000, 0);
}
