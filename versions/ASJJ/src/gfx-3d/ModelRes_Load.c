/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void *RomBin_GetCacheUserValue();
M2C_UNK RomBin_SetCacheUserValue();
s32 RomBin_AcquireCacheEntry();
M2C_UNK RomBin_TreeFind();
s32 RomBin_TreeGetEnd();
s32 RomBin_LoadUnpacked();
M2C_UNK Mem_Resize();
void *Mem_New();
s32 NNS_FndGetSizeForMBlockExpHeap();
M2C_UNK NNS_G3dBindMdlSet();
M2C_UNK NNSi_G3dModifyPolygonAttrMask();
M2C_UNK NNSi_G3dModifyMatFlag();
s32 NNS_G3dGetTex();
void *NNS_G3dGetMdlSet();
M2C_UNK DC_FlushRange();
extern M2C_UNK CVRAMObject_vtable;
extern M2C_UNK CNNSG3dResTex_vtable;
extern s32 gRomBinCache;
extern s32 gScreen;
extern s32 data_027e0004;

/* Loads fileId file fileId (NSBMD) and its textures into VRAM, or shares those already loaded, then sets up the
 * materials. */
void ModelRes_Load(ModelRes *res, u16 fileId) {
    s32 treeNode;
    u16 key;
    s32 temp_r0_4;
    void *romBinCache;
    s32 scratch;
    void *vramTex;
    void *temp_r0_2;
    s32 temp_r0_3;
    void *temp_r1;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    s32 texRes;
    s32 nv;

    res->fileId = fileId;
    romBinCache = (void *) gRomBinCache;
    key         = res->fileId;
    RomBin_TreeFind(&treeNode, romBinCache, &key);
    scratch = treeNode;
    if (scratch == RomBin_TreeGetEnd((u8 *) romBinCache + 4)) {
        res->fileData = RomBin_LoadUnpacked(res->fileId);
        DC_FlushRange(res->fileData, NNS_FndGetSizeForMBlockExpHeap(res->fileData) + 0x20);
        res->modelSet = NNS_G3dGetMdlSet(res->fileData);
        texRes        = NNS_G3dGetTex(res->fileData);
        vramTex       = Mem_New(0x18, 0, 4);
        if (vramTex != NULL) {
            M2C_FIELD(vramTex, M2C_UNK **, 0) = &CVRAMObject_vtable;
            M2C_FIELD(vramTex, s32 *, 4)      = 0;
            M2C_FIELD(vramTex, s32 *, 8)      = 0;
            M2C_FIELD(vramTex, s32 *, 0xC)    = 0;
            M2C_FIELD(vramTex, s8 *, 0x10)    = 0;
            M2C_FIELD(vramTex, s8 *, 0x11)    = 1;
            M2C_FIELD(vramTex, M2C_UNK **, 0) = &CNNSG3dResTex_vtable;
            M2C_FIELD(vramTex, void **, 0x14) = NULL;
        }
        M2C_FIELD(vramTex, s32 *, 0x14) = texRes;
        res->vramTex                    = vramTex;
        RomBin_SetCacheUserValue(gRomBinCache, res->fileId, res->vramTex);
        scratch = 0;
        if (data_027e0004 & (0x20 << gScreen)) {
            data_027e0004 |= 0x200;
            scratch = 1;
        }
        temp_r0_2 = res->vramTex;
        M2C_FIELD(M2C_FIELD(temp_r0_2, void **, 0), M2C_UNK(**)(void *, s32), 4)(temp_r0_2, scratch);
        data_027e0004 &= ~0x200;
        if (texRes != 0) {
            NNS_G3dBindMdlSet(res->modelSet, texRes);
        }
        if ((texRes != 0) && (scratch == 1)) {
            temp_r0_3 = NNS_G3dGetTex(res->fileData);
            if (temp_r0_3 != 0) {
                temp_r0_4 = res->fileData;
                Mem_Resize(temp_r0_4, (temp_r0_3 + M2C_FIELD((void *) temp_r0_3, s32 *, 0x14)) - temp_r0_4);
            }
        }
    } else {
        res->fileData = RomBin_AcquireCacheEntry(gRomBinCache, res->fileId, 1);
        res->modelSet = NNS_G3dGetMdlSet(res->fileData);
        res->vramTex  = RomBin_GetCacheUserValue(gRomBinCache, res->fileId);
        temp_r1       = res->vramTex;
        if (temp_r1 != NULL) {
            M2C_FIELD(temp_r1, u8 *, 0x11) = (u8) (M2C_FIELD(temp_r1, u8 *, 0x11) + 1);
        }
    }
    if (NNS_G3dGetTex(res->fileData) != 0) {
        temp_r3 = res->modelSet;
        NNSi_G3dModifyMatFlag(temp_r3 + M2C_FIELD((temp_r3 + M2C_FIELD(temp_r3, u16 *, 0xE)), s32 *, 0xC), 0, 0x40);
        temp_r3_2 = res->modelSet;
        NNSi_G3dModifyMatFlag(temp_r3_2 + M2C_FIELD((temp_r3_2 + M2C_FIELD(temp_r3_2, u16 *, 0xE)), s32 *, 0xC), 0, 0x80);
    }
    temp_r3_3 = res->modelSet;
    NNSi_G3dModifyPolygonAttrMask(temp_r3_3 + M2C_FIELD((temp_r3_3 + M2C_FIELD(temp_r3_3, u16 *, 0xE)), s32 *, 0xC), 0,
                                  0x3F000000);
    temp_r3_4 = res->modelSet;
    NNSi_G3dModifyPolygonAttrMask(temp_r3_4 + M2C_FIELD((temp_r3_4 + M2C_FIELD(temp_r3_4, u16 *, 0xE)), s32 *, 0xC), 0,
                                  0x8000);
}
