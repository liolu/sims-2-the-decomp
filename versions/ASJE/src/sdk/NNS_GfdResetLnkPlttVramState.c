/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK NNSi_GfdAddNewFreeBlock(M2C_UNK *, M2C_UNK *, M2C_UNK, s32);
s32 NNSi_GfdInitLnkVramBlockPool(s32, u32);
M2C_UNK NNSi_GfdInitLnkVramMan(M2C_UNK *);
extern M2C_UNK data_021430bc;
extern M2C_UNK data_021430c0;

/* Library function: resets the palette VRAM manager. */
void NNS_GfdResetLnkPlttVramState(void) {
    M2C_FIELD(&data_021430bc, s32 *, 4) =
        NNSi_GfdInitLnkVramBlockPool(M2C_FIELD(&data_021430bc, s32 *, 0xC), (u32) M2C_FIELD(&data_021430bc, u32 *, 0x10) >> 4);
    NNSi_GfdInitLnkVramMan(&data_021430bc);
    NNSi_GfdAddNewFreeBlock(&data_021430bc, &data_021430c0, 0, M2C_FIELD(&data_021430bc, s32 *, 8));
}
