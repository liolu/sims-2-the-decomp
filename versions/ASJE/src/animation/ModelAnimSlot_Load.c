/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK RomBin_Unload(u16);
s32 RomBin_LoadUnpacked(u16);
s32 Mem_GetMainAllocator();
M2C_UNK NNS_G3dAnmObjInit(s32, s32, M2C_UNK, M2C_UNK);
M2C_UNK NNS_G3dFreeAnmObj(s32, s32);
s32 NNS_G3dAllocAnmObj(s32, s32, M2C_UNK);
s32 NNS_G3dGetAnmByIdx(s32, M2C_UNK);

/* Loads animation file anim for model model into slot slot; unless keepOld is 1, frees the old animation first. */
void ModelAnimSlot_Load(void *slot, u16 anim, M2C_UNK model, s32 keepOld) {
    s32 animRes;

    if ((keepOld != 1) && (M2C_FIELD(slot, volatile s32 *, 0) != 0)) {
        NNS_G3dFreeAnmObj(Mem_GetMainAllocator(), M2C_FIELD(slot, volatile s32 *, 0));
        RomBin_Unload(M2C_FIELD(slot, volatile u16 *, 4));
        M2C_FIELD(slot, volatile s32 *, 0) = 0;
    }
    M2C_FIELD(slot, volatile u16 *, 4) = anim;
    animRes                            = NNS_G3dGetAnmByIdx(RomBin_LoadUnpacked(anim), 0);
    M2C_FIELD(slot, volatile s32 *, 0) = NNS_G3dAllocAnmObj(Mem_GetMainAllocator(), animRes, model);
    NNS_G3dAnmObjInit(M2C_FIELD(slot, volatile s32 *, 0), animRes, model, 0);
}
