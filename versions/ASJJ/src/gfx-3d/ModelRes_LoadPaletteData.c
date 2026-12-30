/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern void *NNS_G3dGetTex(void *);
extern void DC_FlushRange(s32, s32);
extern void GX_BeginLoadTexPltt(void);
extern void GX_LoadTexPltt(s32, s32, s32);
extern void GX_EndLoadTexPltt(void);
extern s32 NNS_GfdRegisterNewVramTransferTask(s32, s32, s32, s32);

/* Replaces paletteIndex paletteIndex of the model in VRAM with colors colors of size size at offset offset; a
 * non-zero arg5 copies immediately, otherwise it queues. */
s32 ModelRes_LoadPaletteData(u8 *res, s32 paletteIndex, s32 colors, s32 size, s32 offset, u8 arg5) {
    u8 *texRes;
    u32 r1;
    u32 r2;
    u32 vramBase;
    u32 paletteOffset;
    if (((ModelRes *) res)->textureFlags & 1) {
        texRes = NNS_G3dGetTex(*(void **) res);
        {
            u8 *src                  = (u8 *) ((ModelRes *) res)->vramTex;
            *(u32 *) (texRes + 8)    = *(u32 *) (src + 4);
            *(u32 *) (texRes + 0x18) = *(u32 *) (src + 8);
            *(u32 *) (texRes + 0x2C) = *(u32 *) (src + 0xC);
        }
    }
    texRes   = NNS_G3dGetTex(*(void **) res);
    r2       = *(u32 *) (texRes + 0x2C);
    r1       = r2 & 0xFFFF;
    vramBase = r1 << 3;
    texRes   = NNS_G3dGetTex(*(void **) res);
    {
        u32 off       = *(u16 *) (texRes + 0x34);
        u8 *p2        = texRes + off;
        u32 off2      = *(u16 *) (p2 + 6);
        u32 val       = *(u16 *) (p2 + off2);
        u8 *addr      = p2 + off2;
        r2            = *(u16 *) (addr + val * paletteIndex + 4);
        paletteOffset = (r2 << 3) + offset;
    }
    NNS_G3dGetTex(*(void **) res);
    if (arg5 != 0) {
        DC_FlushRange(colors, size);
        GX_BeginLoadTexPltt();
        GX_LoadTexPltt(colors, vramBase + paletteOffset, size);
        GX_EndLoadTexPltt();
        return 1;
    }
    return NNS_GfdRegisterNewVramTransferTask(1, vramBase + paletteOffset, colors, size) != 0;
}
