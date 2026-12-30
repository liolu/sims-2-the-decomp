/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 a, b;
} P2;
typedef struct {
    P2 p[4];
} T8;
typedef struct {
    u8 a[4];
} B4;

typedef struct S1a4 {
    u32 unk0;
    u8 *res;
} S1a4;

typedef struct Obj {
    u8 pad0[0xa];
    u16 state;
    u8 pad1[0x14c - 0xc];
    u8 f14c[0x1a4 - 0x14c];
    S1a4 s1a4;
    u8 pad2[0x220 - 0x1ac];
    u16 f220;
    u16 f222;
    u16 f224;
    u16 f226;
    u16 f228;
    u8 pad3[0x23c - 0x22a];
    u8 b23c[4];
    u8 b240;
} Obj;

extern void ModelAnim_SetNodeVisible(void *, u32, s32);
extern s32 RomBin_Get(s32);
extern void ModelRes_LoadPaletteData(void *, s32, s32, s32, s32, s32);
extern s32 RomBin_GetUnpacked(s32);
extern void ModelRes_LoadTextureData(void *, s32, s32, s32, s32);
extern B4 gHeroPartBaseNodes;
extern T8 data_0212f6e8;
extern T8 data_0212f708;
extern T8 data_0212f6f8;

static inline u8 GetB(s32 i) {
    B4 t = gHeroPartBaseNodes;
    return t.a[i];
}

static inline u8 Cur(Obj *o, s32 i) {
    return o->b23c[i] - GetB(i);
}

static inline void SetBase(Obj *o) {
    T8 t1;
    T8 t2;
    u32 idx;
    s32 r;

    t1  = data_0212f708;
    t2  = data_0212f6e8;
    idx = Cur(o, 0);
    r   = ((u16 *) &t2)[idx];
    if (o->state == 0x3a) {
        r = ((u16 *) &t1)[idx];
    }
    r = RomBin_GetUnpacked(r);
    ModelRes_LoadTextureData(&o->s1a4, 0, r, 0x1000, 0);
}

static inline void Set222(Obj *o, u16 v, s32 force) {
    if (force == 0 && o->f222 == v) {
        return;
    }
    o->f222 = v;
    ModelRes_LoadTextureData(&o->s1a4, 3, RomBin_GetUnpacked(v), 0x1000, 0);
}

static inline void Set224(Obj *o, u16 v, s32 force) {
    if (force == 0 && o->f224 == v) {
        return;
    }
    o->f224 = v;
    ModelRes_LoadTextureData(&o->s1a4, 2, RomBin_GetUnpacked(v), 0x1000, 0);
}

static inline u8 At(B4 t, s32 i) {
    return t.a[i];
}

static inline u8 Rel(Obj *o, B4 *t, s32 i) {
    return o->b23c[i] - At(*t, i);
}

static inline void Put(Obj *o, s32 i, u8 v) {
    ModelAnim_SetNodeVisible(o->f14c, o->b23c[i], 0);
    o->b23c[i] = v;
    ModelAnim_SetNodeVisible(o->f14c, o->b23c[i], 1);
}

static inline void Change(Obj *o, B4 t, s32 i, s32 n) {
    Put(o, i, t.a[i] + n);
}

static inline void SetFrame(Obj *o, s32 i, s32 n) {
    B4 t = gHeroPartBaseNodes;
    if (Rel(o, &t, i) != n) {
        Change(o, t, i, n);
    }
}

static inline void ChangeN(Obj *o, B4 t, s32 i, u8 n) {
    n += t.a[i];
    Put(o, i, n);
}

static inline void SetFrameN(Obj *o, s32 i, u8 n) {
    B4 t = gHeroPartBaseNodes;
    if (Rel(o, &t, i) != n) {
        ChangeN(o, t, i, n);
    }
}

/* Dresses the male Sim (id other than 0x39) in special outfit 1 or 2: dedicated nodes, textures and palettes. */
void CActorHero_WearSpecialOutfitMale(Obj *self, s32 outfit) {
    T8 outfitTable = data_0212f6f8;
    P2 *p          = outfitTable.p;
    s32 palette;
    u8 variant;

    if (self->state == 0x3a && outfit == 2) {
        p = &outfitTable.p[2];
    }
    if ((u16) (outfit + 0xffff) <= 1) {
        SetFrame(self, 1, 0);
        palette = RomBin_Get(p[0].b);
        ModelRes_LoadPaletteData(&self->s1a4, 3, palette + 0xa0, outfit == 1 ? 0xa0 : 0x60, 0xa0, 0);
        Set222(self, p[0].a, 1);
        self->f226 = 0xffff;
        variant    = 3;
        if (outfit == 2) {
            variant = 1;
        }
        SetFrameN(self, 2, variant);
        palette = RomBin_Get(p[1].b);
        if (outfit == 1) {
            ModelRes_LoadPaletteData(&self->s1a4, 0, palette + 0x120, 0xe0, 0x120, 0);
        } else {
            ModelRes_LoadPaletteData(&self->s1a4, 0, palette + 0xa0, 0x160, 0xa0, 0);
        }
        Set224(self, p[1].a, 1);
        self->f228 = 0xffff;
        if (outfit == 1) {
            SetFrame(self, 0, 7);
            ModelRes_LoadPaletteData(&self->s1a4, 0, RomBin_Get(0x128d) + 0xa0, 0x80, 0xa0, 0);
            ModelRes_LoadTextureData(&self->s1a4, 0, RomBin_GetUnpacked(0x128c), 0x1000, 0);
        } else {
            SetFrame(self, 0, 0);
            SetBase(self);
        }
    }
    self->b240 = outfit;
}
