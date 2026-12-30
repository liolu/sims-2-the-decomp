/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK RomBin_Unload(u16);
s32 Mem_GetMainAllocator();
M2C_UNK NNS_G3dFreeAnmObj(s32, s32);

/* Animation slot destructor: frees the animation object and its file if they exist. */
void *ModelAnimSlot_Dtor(void *slot) {
    if (M2C_FIELD(slot, volatile s32 *, 0) != 0) {
        NNS_G3dFreeAnmObj(Mem_GetMainAllocator(), M2C_FIELD(slot, volatile s32 *, 0));
        RomBin_Unload(M2C_FIELD(slot, volatile u16 *, 4));
        M2C_FIELD(slot, volatile s32 *, 0) = 0;
    }
    return slot;
}
