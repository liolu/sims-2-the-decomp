/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK NNS_GfdResetLnkTexVramState();
extern M2C_UNK *gAllocTexVramFunc;
extern M2C_UNK *data_02138a6c;
extern M2C_UNK data_021431e0;
extern M2C_UNK NNS_GfdFreeLnkTexVram;
extern M2C_UNK NNS_GfdAllocLnkTexVram;

/* Library function: initializes the linked list manager of texture VRAM. */
void NNS_GfdInitLnkTexVramManager(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    M2C_FIELD(&data_021431e0, s32 *, 0xC)  = arg0;
    M2C_FIELD(&data_021431e0, s32 *, 0x10) = arg1;
    M2C_FIELD(&data_021431e0, s32 *, 0x14) = arg2;
    M2C_FIELD(&data_021431e0, s32 *, 0x18) = arg3;
    NNS_GfdResetLnkTexVramState();
    if (arg4 == 0) {
        return;
    }
    gAllocTexVramFunc = &NNS_GfdAllocLnkTexVram;
    data_02138a6c     = &NNS_GfdFreeLnkTexVram;
}
