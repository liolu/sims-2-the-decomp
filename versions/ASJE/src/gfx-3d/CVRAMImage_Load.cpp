/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
void DC_FlushRange(void *p, u32 size);
void GX_BeginLoadTexPltt(void);
void GX_LoadTexPltt(void *, u32, u32);
void GX_EndLoadTexPltt(void);
void GX_BeginLoadTex(void);
void GX_LoadTex(void *, u32, u32);
void GX_EndLoadTex(void);
extern u32 (*gAllocTexVramFunc)(u32, s32, s32);
extern s32 (*data_0213892c)(u32);
extern u32 (*gAllocPlttVramFunc)(u32, s32, s32);
}

struct Res {
    void *texData;
    void *plttData;
    u16 plttSize;
    u16 pad;
    u32 unkC;
    u32 texSize;
    u8 pad2[6];
    u8 fmt;
};

static inline u32 GetKeyAddr(u32 key) {
    return (key & 0xffff) << 3;
}

class Tex {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    u32 texKey;
    u32 unk8;
    u32 plttKey;
    u8 loaded;
    Res *res;
    s32 Load(s32 now);
};

extern "C" s32 CVRAMImage_Load(Tex *t, s32 now);

/* Reserves VRAM for the image and its palette, then copies them; a non-zero now copies immediately. Returns 0 if
 * there is no room. */
s32 CVRAMImage_Load(Tex *t, s32 now) {
    Res *source = t->res;
    if (source != 0) {
        u32 texSize  = source->texSize;
        u32 plttSize = source->plttSize;
        s32 is4x4    = source->fmt == 5;
        if (texSize != 0) {
            t->texKey = gAllocTexVramFunc(texSize, is4x4, 0);
            if (GetKeyAddr(t->texKey) == 0) {
                is4x4 = 0;
            }
            if (t->texKey == 0) {
                return 0;
            }
        }
        if (plttSize != 0) {
            t->plttKey = gAllocPlttVramFunc(plttSize, is4x4, 0);
            if (t->plttKey == 0) {
                if (texSize != 0) {
                    data_0213892c(t->texKey);
                }
                return 0;
            }
        }
        if (now) {
            if (t->res->plttSize != 0) {
                DC_FlushRange(t->res->plttData, t->res->plttSize);
                GX_BeginLoadTexPltt();
                GX_LoadTexPltt(t->res->plttData, GetKeyAddr(t->plttKey), t->res->plttSize);
                GX_EndLoadTexPltt();
            }
            if (t->res->texSize != 0) {
                DC_FlushRange(t->res->texData, t->res->texSize);
                GX_BeginLoadTex();
                GX_LoadTex(t->res->texData, GetKeyAddr(t->texKey), t->res->texSize);
                GX_EndLoadTex();
            }
        } else {
            t->f3();
        }
    }
    t->loaded = 1;
    return 1;
}
