/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK NNS_GfdResetLnkPlttVramState();
extern M2C_UNK *gAllocPlttVramFunc;
extern M2C_UNK *gFreePlttVramFunc;
extern M2C_UNK data_021431fc;
extern M2C_UNK NNS_GfdFreeLnkPlttVram;
extern M2C_UNK NNS_GfdAllocLnkPlttVram;

/* Library function: initializes the linked list manager of palette VRAM. */
void NNS_GfdInitLnkPlttVramManager(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_FIELD(&data_021431fc, s32 *, 8)    = arg0;
    M2C_FIELD(&data_021431fc, s32 *, 0xC)  = arg1;
    M2C_FIELD(&data_021431fc, s32 *, 0x10) = arg2;
    NNS_GfdResetLnkPlttVramState();
    if (arg3 == 0) {
        return;
    }
    gAllocPlttVramFunc = &NNS_GfdAllocLnkPlttVram;
    gFreePlttVramFunc  = &NNS_GfdFreeLnkPlttVram;
}
