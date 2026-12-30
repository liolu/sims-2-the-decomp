/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK RomBin_Unload(u16);
s32 RomBin_LoadUnpacked(u16);
s32 Mem_GetMainAllocator();
M2C_UNK NNS_G3dAnmObjInit(s32, s32, M2C_UNK, M2C_UNK);
M2C_UNK NNS_G3dFreeAnmObj(s32, s32);
s32 NNS_G3dAllocAnmObj(s32, s32, M2C_UNK);
s32 NNS_G3dGetAnmByIdx(s32, M2C_UNK);

typedef struct Func020b8e94Obj {
    union {
        s32 s;
        u32 u;
    } unk_00;
    u16 unk_04;
} Func020b8e94Obj;

/* Loads animation file anim for model model into slot slot; unless keepOld is 1, frees the old animation first. */
void ModelAnimSlot_Load(void *slot, u16 anim, M2C_UNK model, s32 keepOld) {
    Func020b8e94Obj *obj = slot;
    s32 animRes;

    if ((keepOld != 1) && (obj->unk_00.u != 0)) {
        NNS_G3dFreeAnmObj(Mem_GetMainAllocator(), obj->unk_00.s);
        RomBin_Unload(obj->unk_04);
        obj->unk_00.s = 0;
    }
    obj->unk_04   = anim;
    animRes       = NNS_G3dGetAnmByIdx(RomBin_LoadUnpacked(anim), 0);
    obj->unk_00.s = NNS_G3dAllocAnmObj(Mem_GetMainAllocator(), animRes, model);
    NNS_G3dAnmObjInit(obj->unk_00.s, animRes, model, 0);
}
