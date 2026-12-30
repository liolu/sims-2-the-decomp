/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Obj {
    u8 pad0[4];
    u8 *p4;
    u8 pad8[0x28];
    u8 *src;
    u8 *dst;
    u8 pad38[0x10];
    u32 pal;
} Obj;

void ModelRes_LoadTextureData(u8 *, s32, u8 *, s32, s32);
u8 *RomBin_Get(s32);
void ModelRes_LoadPaletteData(u8 *, s32, u8 *, s32, s32, s32);

/* Converts the 48 x 32 grid (1 byte per pixel) to a 4-bit texture, sends it to the model and changes the palette
 * (file 0x178C) if needed. */
void CArtGalleryPaintingController_UploadTexture(Obj *self) {
    s32 i;
    u8 *texel;
    s32 j;
    s32 dstOffset;
    s32 srcOffset;

    for (i = 0, dstOffset = 0, srcOffset = 0; i < 32; i++, dstOffset += 32, srcOffset += 48) {
        texel = self->dst + dstOffset;
        for (j = 0; j < 48; j += 2) {
            *texel++ = ((srcOffset + self->src)[(u32) (j + 1)] << 4) | (srcOffset + self->src)[j];
        }
    }
    ModelRes_LoadTextureData(self->p4 + 0x1a4, 0, self->dst, 0x400, 0);
    if (self->pal != self->src[0x605]) {
        u8 *p = RomBin_Get(0x178c) + self->src[0x605] * 32;
        ModelRes_LoadPaletteData(self->p4 + 0x1a4, 0, p, 0x20, 0, 0);
        self->pal = self->src[0x605];
    }
}
