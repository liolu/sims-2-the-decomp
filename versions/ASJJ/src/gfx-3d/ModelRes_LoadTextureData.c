/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void *NNS_G3dGetTex(void *a);
void DC_FlushRange(s32 a, s32 b);
void GX_BeginLoadTex(void);
void GX_LoadTex(s32 a, s32 b, s32 c);
void GX_EndLoadTex(void);
s32 NNS_GfdRegisterNewVramTransferTask(s32 a, s32 b, s32 c, s32 d);

/* Replaces in VRAM the pixels of textureIndex textureIndex of the model with data data of size size; a non-zero
 * arg4 copies immediately, otherwise it queues. */
s32 ModelRes_LoadTextureData(u8 *res, s32 textureIndex, s32 data, s32 size, u8 arg4) {
    u8 *texRes;
    u8 *q;
    u8 *s;
    u8 *o;
    u8 *pa;
    u8 *pq;
    s32 r3;
    s32 off;
    s32 vramBase;
    s32 texOffset;
    s32 w;

    if (((ModelRes *) res)->textureFlags & 1) {
        texRes                   = NNS_G3dGetTex(*(void **) res);
        o                        = (u8 *) ((ModelRes *) res)->vramTex;
        *(s32 *) (texRes + 8)    = *(s32 *) (o + 4);
        *(s32 *) (texRes + 0x18) = *(s32 *) (o + 8);
        *(s32 *) (texRes + 0x2c) = *(s32 *) (o + 0xc);
    }
    q         = NNS_G3dGetTex(*(void **) res);
    vramBase  = (*(u32 *) (q + 8) & 0xffff) << 3;
    s         = NNS_G3dGetTex(*(void **) res);
    off       = *(u16 *) (s + 0x42);
    pa        = s + 0x3c;
    r3        = *(u16 *) (pa + off);
    pq        = pa + off;
    w         = *(s32 *) (pq + r3 * textureIndex + 4);
    texOffset = (w & 0xffff) << 3;
    NNS_G3dGetTex(*(void **) res);
    if (arg4 != 0) {
        DC_FlushRange(data, size);
        GX_BeginLoadTex();
        GX_LoadTex(data, vramBase + texOffset, size);
        GX_EndLoadTex();
        return 1;
    }
    return NNS_GfdRegisterNewVramTransferTask(0, vramBase + texOffset, data, size) != 0;
}
