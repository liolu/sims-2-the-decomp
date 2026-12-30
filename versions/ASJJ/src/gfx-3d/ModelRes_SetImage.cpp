/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual M2C_UNK f3();
};
struct VCX {
    virtual void f0();
    virtual s32 f1(s32);
};
struct VC1 {
    virtual void f0();
    virtual void f1();
    virtual M2C_UNK f2();
};

extern "C" void *RomBin_GetCacheUserValue(...);
extern "C" M2C_UNK RomBin_SetCacheUserValue(...);
extern "C" M2C_UNK Mem_Delete(...);
extern "C" void *Mem_New(...);
extern "C" M2C_UNK CVRAMObject_vtable;
extern "C" M2C_UNK CVRAMImage_vtable;
extern "C" s32 gRomBinCache;
extern "C" s32 gScreen;
extern "C" s32 data_027e0004;

/* Dresses the model with image image instead of its original texture: creates a CVRAMImage on the first call, then
 * only reloads the data. */
extern "C" void ModelRes_SetImage(ModelRes *res, s32 image) {
    M2C_UNK immediate;
    void *vramImage;
    void *cacheUserValue;
    void *newImage;

    if (res->textureFlags & 2) {
        vramImage                         = res->vramTex;
        M2C_FIELD(vramImage, s32 *, 0x14) = image;
        ((VC0 *) (vramImage))->f3();
        return;
    }
    cacheUserValue = RomBin_GetCacheUserValue(gRomBinCache, res->fileId);
    if (cacheUserValue != NULL) {
        M2C_FIELD(cacheUserValue, u8 *, 0x11) = (u8) (M2C_FIELD(cacheUserValue, u8 *, 0x11) - 1);
        if (M2C_FIELD(cacheUserValue, u8 *, 0x11) == 0) {
            ((VC1 *) (cacheUserValue))->f2();
            Mem_Delete(cacheUserValue);
            RomBin_SetCacheUserValue(gRomBinCache, res->fileId, 0);
        }
    }
    newImage = Mem_New(0x18, 3, 4);
    if (newImage != NULL) {
        M2C_FIELD(newImage, M2C_UNK **, 0) = &CVRAMObject_vtable;
        M2C_FIELD(newImage, s32 *, 4)      = 0;
        M2C_FIELD(newImage, s32 *, 8)      = 0;
        M2C_FIELD(newImage, s32 *, 0xC)    = 0;
        M2C_FIELD(newImage, s8 *, 0x10)    = 0;
        M2C_FIELD(newImage, s8 *, 0x11)    = 1;
        M2C_FIELD(newImage, M2C_UNK **, 0) = &CVRAMImage_vtable;
        M2C_FIELD(newImage, s32 *, 0x14)   = 0;
    }
    M2C_FIELD(newImage, s32 *, 0x14) = image;
    if (data_027e0004 & (0x20 << gScreen)) {
        immediate = 1;
    } else {
        immediate = 0;
    }
    if (((VCX *) (newImage))->f1(immediate) == 0) {
        if (newImage != NULL) {
            M2C_FIELD(newImage, M2C_UNK **, 0) = &CVRAMImage_vtable;
            Mem_Delete(newImage);
        }
        res->vramTex = 0;
        return;
    }
    res->vramTex      = newImage;
    res->textureFlags = 3U;
}
