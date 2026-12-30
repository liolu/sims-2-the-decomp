/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Set(s32 *, M2C_UNK, M2C_UNK);
s32 *Mem_NewArray(M2C_UNK, M2C_UNK, M2C_UNK);
s32 *Mem_New(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK ModelRes_LoadPaletteData(s32, M2C_UNK, M2C_UNK *, M2C_UNK, s32, s32);
extern M2C_UNK data_02124b0c;
extern s32 *data_0213e6c4;
extern s32 *data_0213e6c8;

/* Starts arcade mode 9, which has no gameplay, on machine machine; the generic machine (object 0xA4) picks its
 * mode at random. */
void ArcadeCross_Enter(s32 machine) {
    s32 *state;
    s32 *image;

    state         = Mem_New(4, 3, 4);
    data_0213e6c8 = state;
    Mem_Set(state, 0, 4);
    image         = Mem_NewArray(0x1000, 3, 4);
    data_0213e6c4 = image;
    Mem_Set(image, 0, 0x1000);
    *data_0213e6c8 = machine;
    ModelRes_LoadPaletteData(*data_0213e6c8 + 0x1A4, 1, &data_02124b0c, 8, 0, 0);
}
