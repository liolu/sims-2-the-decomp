/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual void f1();
    virtual M2C_UNK f2();
};
struct VC1 {
    virtual void f0();
    virtual void f1();
    virtual M2C_UNK f2();
};

extern "C" M2C_UNK RomBin_SetCacheUserValue(s32, u16, M2C_UNK);
extern "C" M2C_UNK RomBin_TreeFind(void **, s32, u16 *);
extern "C" M2C_UNK RomBin_Unload(u16);
extern "C" M2C_UNK Mem_Delete(void *);
extern "C" M2C_UNK NNS_G3dReleaseMdlSet(s32);
extern "C" M2C_UNK NNS_G3dBindMdlSet(s32, void *);
extern "C" void *NNS_G3dGetTex(s32);
extern "C" s32 gRomBinCache;

/* Detaches the model's texture, decrements its share count, removes it from VRAM on last use and releases the
 * file. */
extern "C" void ModelRes_Unload(ModelRes *res) {
    void *treeNode;
    u16 key;
    void *texRes;
    void *temp_r0_2;
    void *temp_r0_3;
    void *temp_r1;
    void *vramTex;

    if (res->textureFlags & 1) {
        texRes                         = NNS_G3dGetTex(res->fileData);
        vramTex                        = res->vramTex;
        M2C_FIELD(texRes, s32 *, 8)    = (s32) M2C_FIELD(vramTex, s32 *, 4);
        M2C_FIELD(texRes, s32 *, 0x18) = (s32) M2C_FIELD(vramTex, s32 *, 8);
        M2C_FIELD(texRes, s32 *, 0x2C) = (s32) M2C_FIELD(vramTex, s32 *, 0xC);
        NNS_G3dReleaseMdlSet((s32) res->modelSet);
        NNS_G3dBindMdlSet((s32) res->modelSet, NNS_G3dGetTex(res->fileData));
    }
    key = res->fileId;
    RomBin_TreeFind(&treeNode, gRomBinCache, &key);
    if (((u32) (M2C_FIELD(M2C_FIELD(treeNode, void **, 0x10), s32 *, 8) << 9) >> 0x19) == 1) {
        temp_r0_2 = res->vramTex;
        if (temp_r0_2 != NULL) {
            ((VC0 *) (temp_r0_2))->f2();
            Mem_Delete(res->vramTex);
            res->vramTex = NULL;
        }
        RomBin_SetCacheUserValue(gRomBinCache, res->fileId, 0);
    } else {
        temp_r1                        = res->vramTex;
        M2C_FIELD(temp_r1, u8 *, 0x11) = (u8) (M2C_FIELD(temp_r1, u8 *, 0x11) - 1);
        temp_r0_3                      = res->vramTex;
        if (M2C_FIELD(temp_r0_3, u8 *, 0x11) == 0) {
            ((VC1 *) (temp_r0_3))->f2();
            Mem_Delete(res->vramTex);
            res->vramTex = NULL;
        }
    }
    RomBin_Unload(res->fileId);
    res->fileData = 0;
    res->modelSet = 0;
    res->fileId   = 0xFFFFU;
}
