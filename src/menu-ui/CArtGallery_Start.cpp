/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} C16;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;
typedef struct {
    u16 pri : 2;
    u16 cb : 3;
    u16 r5 : 3;
    u16 sb : 5;
    u16 r13 : 3;
} BgCnt;

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec2 {
    Fx32 x, y;
};

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(u8 v);
};

struct Spr {
    void *vt;
    u32 f4;
    u8 pad8[2];
    u16 fa;
    u8 padc[8];
    u32 f14;
    u8 pad18[0x50 - 0x18];
    Fx32 x;
    Fx32 y;
    u8 pad58[0x90 - 0x58];
    void *f90;
    s32 f94;
    s32 f98;
    u8 f9c;
    u8 f9d;
};

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[0x300];
} Blk;

typedef struct {
    union {
        Blk b;
        u8 rows[0x20][0x30];
    };
    s32 f600;
    u8 f604, f605, f606;
} G;
typedef struct {
    G *p;
    u8 pad4[0x30];
    s32 f34;
    u8 f38;
    u8 f39;
} GG;

struct Obj {
    u8 pad0[0x30];
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    u8 pad40[0x650 - 0x40];
    Blk b650;
    s32 fc50;
    u8 fc54, fc55, fc56;
    u8 padc57[0xc69 - 0xc57];
    u8 fc69;
    u8 padc6a[2];
    s32 fc6c;
    Spr *fc70[10];
    Spr *fc98;
    Spr *fc9c;
    Spr *fca0;
    Spr *fca4;
    Spr *fca8[15];
    u8 *fce4;
};

extern "C" {
extern C16 data_021249e4;
extern C16 data_021249e8;
extern C16 data_021249ec;
extern C16 data_021249f0;
extern BgCnt data_021249e0;
extern u8 *gGame;
extern GG gArtGallery;
extern u16 data_02124a18[];
extern u8 CActorStylusPushbutton_vtable[];
extern u8 data_02124ae4[];
extern u8 data_02124ad4[];
extern u8 data_02124a24[];
extern u8 data_02124a34[];
extern Vec2 data_0213e5dc[];
extern Vec2 data_0213e64c[];
extern u8 CToolButton_vtable[];
extern u8 CArrowButton_vtable[];
extern u8 CPaletteButton_vtable[];
extern u8 data_02124af4[];
extern u8 data_02124afc[];
extern u8 data_02124b04[];

void Screen_SetVideoModeAndReset(s32);
void Screen_SetVisiblePlanes(s32);
void Bg_SetControl(s32, C16);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void CPopupManager_LoadGraphics(u8 *);
u8 *Mem_New(s32, s32, s32);
void Palette_LoadObjFile(u16, s32, s32);
s32 RomBin_Load(s32);
void IActorStylus_Ctor(Spr *, u16);
void IActorStylus_SetRegionBox(Spr *, Fx32, Fx32, Fx32, Fx32);
void IActorStylus_ShareRegion(Spr *, Spr *);
void CActorSprite_SetResource(Spr *, void *);
void CArtGallery_SelectTool(Obj *, s32);
void Sound_Play(s32);
void Palette_LoadBgData(void *, s32, s32);

static inline void Show(s32 bg, s32 id) {
    U16Pair p;
    U8Quad q;
    u8 *pb;
    u16 *ph;
    pb    = (u8 *) &q;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &p;
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(bg, id, 0, 0, 0, 0x100, p, q, 0);
}

static inline void ShowZ(s32 bg, s32 id) {
    Show(bg, id);
}

/* Opens the painting screen: loads backgrounds 0x178D to 0x178F, creates 10 tools, 2 arrows, 15 colors, undo and
 * done, then copies the canvas (48x32) to edit. */
void CArtGallery_Start(Obj *self) {
    u8 *popup;
    G *canvas;
    Spr *sprite;
    s32 i;

    Screen_SetVideoModeAndReset(0);
    Screen_SetVisiblePlanes(0x1000);
    Bg_SetControl(3, data_021249e4);
    ShowZ(3, 0x178f);
    Bg_SetControl(2, data_021249e8);
    ShowZ(2, 0x178e);
    Bg_SetControl(1, data_021249ec);
    ShowZ(1, 0x178d);
    Bg_SetControl(1, data_021249f0);
    ShowZ(1, 0x178d);
    popup                                 = gGame;
    ((CPopupManager *) popup)->unk_D90    = 0;
    ((CPopupManager *) popup)->unk_D94    = data_021249e0.cb;
    ((CPopupManager *) popup)->unk_D98    = data_021249e0.sb;
    ((CPopupManager *) popup)->unk_DA0    = 0xf;
    ((CPopupManager *) popup)->unk_D9C    = 0;
    ((CPopupManager *) popup)->unk_DA4    = 1;
    ((CPopupManager *) popup)->unk_DA5    = 0;
    ((CPopupManager *) popup)->popupState = 0;
    CPopupManager_LoadGraphics(popup);
    if (gArtGallery.p == 0) {
        canvas = (G *) Mem_New(0x608, 3, 4);
        if (canvas != 0) {
            u32 r;
            u32 c;
            canvas->f605 = 0;
            for (r = 0; r < 0x20; r++) {
                for (c = 0; c < 0x30; c++) {
                    canvas->rows[r][c] = 1;
                }
            }
            canvas->f600 = 4;
        }
        gArtGallery.p = canvas;
    }
    for (i = 0; i < 5; i++) {
        Palette_LoadObjFile(data_02124a18[i], (i + 1) * 16, 16);
    }
    self->fce4 = (u8 *) RomBin_Load(0x178c);

    sprite = (Spr *) Mem_New(0xa0, 0, 4);
    if (sprite != 0) {
        IActorStylus_Ctor(sprite, 0xb);
        sprite->vt  = CActorStylusPushbutton_vtable;
        sprite->f90 = data_02124ae4;
        sprite->f94 = data_02124a24[0xb];
        sprite->f98 = 0;
        sprite->f9c = 1;
        sprite->f9d = 0;
        ((VA *) sprite)->f9(sprite->f9d);
    }
    sprite->f14 = (sprite->f14 & ~0xc00) | 0x400;
    IActorStylus_SetRegionBox(sprite, Fx32(0), Fx32(0), Fx32(0x18000), Fx32(0x18000));
    sprite->x  = data_0213e5dc[11].x;
    sprite->y  = data_0213e5dc[11].y;
    self->fc9c = sprite;

    sprite = (Spr *) Mem_New(0xa0, 0, 4);
    if (sprite != 0) {
        IActorStylus_Ctor(sprite, 10);
        sprite->vt  = CActorStylusPushbutton_vtable;
        sprite->f90 = data_02124ad4;
        sprite->f94 = data_02124a24[0xb];
        sprite->f98 = 0;
        sprite->f9c = 1;
        sprite->f9d = 0;
        ((VA *) sprite)->f9(sprite->f9d);
    }
    sprite->f14 = (sprite->f14 & ~0xc00) | 0x400;
    IActorStylus_ShareRegion(sprite, self->fc9c);
    sprite->x  = data_0213e5dc[10].x;
    sprite->y  = data_0213e5dc[10].y;
    self->fc98 = sprite;

    for (i = 0; i <= 9; i++) {
        sprite = (Spr *) Mem_New(0x94, 0, 4);
        if (sprite != 0) {
            IActorStylus_Ctor(sprite, i);
            sprite->vt  = CToolButton_vtable;
            sprite->f90 = self;
        }
        sprite->f14 = (sprite->f14 & ~0xc00) | 0x400;
        sprite->x   = data_0213e5dc[i].x;
        sprite->y   = data_0213e5dc[i].y;
        IActorStylus_ShareRegion(sprite, self->fc9c);
        sprite->f14 = (sprite->f14 & ~0xf000) | ((data_02124a24[sprite->fa] & 0xf) << 12);
        CActorSprite_SetResource(sprite, data_02124a34 + sprite->fa * 16);
        self->fc70[i] = sprite;
    }

    sprite = (Spr *) Mem_New(0x94, 0, 4);
    if (sprite != 0) {
        IActorStylus_Ctor(sprite, 0xc);
        sprite->vt  = CArrowButton_vtable;
        sprite->f90 = self;
    }
    sprite->f14 = (sprite->f14 & ~0xf000) | ((data_02124a24[0xc] & 0xf) << 12);
    sprite->f14 = (sprite->f14 & ~0xc00) | 0x400;
    CActorSprite_SetResource(sprite, data_02124af4);
    sprite->x = data_0213e5dc[12].x;
    sprite->y = data_0213e5dc[12].y;
    IActorStylus_ShareRegion(sprite, self->fc9c);
    self->fca0 = sprite;

    sprite = (Spr *) Mem_New(0x94, 0, 4);
    if (sprite != 0) {
        IActorStylus_Ctor(sprite, 0xd);
        sprite->vt  = CArrowButton_vtable;
        sprite->f90 = self;
    }
    sprite->f14 = (sprite->f14 & ~0xf000) | ((data_02124a24[0xd] & 0xf) << 12);
    sprite->f14 = (sprite->f14 & ~0xc00) | 0x400;
    CActorSprite_SetResource(sprite, data_02124afc);
    sprite->x = data_0213e5dc[13].x;
    sprite->y = data_0213e5dc[13].y;
    IActorStylus_ShareRegion(sprite, self->fc9c);
    self->fca4 = sprite;

    for (i = 0; i < 15; i++) {
        sprite = (Spr *) Mem_New(0x94, 0, 4);
        if (sprite != 0) {
            IActorStylus_Ctor(sprite, i);
            sprite->vt  = CPaletteButton_vtable;
            sprite->f90 = self;
        }
        sprite->f14 = (sprite->f14 & ~0xc00) | 0xc00;
        sprite->f14 = (sprite->f14 & ~0xf000) | 0x5000;
        sprite->x   = data_0213e64c[i].x;
        sprite->y   = data_0213e64c[i].y;
        IActorStylus_SetRegionBox(sprite, Fx32(0), Fx32(0), Fx32(0x18000), Fx32(0x14000));
        CActorSprite_SetResource(sprite, data_02124b04);
        sprite->f4 &= ~1;
        self->fca8[i] = sprite;
    }

    self->f3c  = 0;
    self->f38  = 3;
    self->fc69 = 0;
    {
        G *gp      = gArtGallery.p;
        self->b650 = gp->b;
        self->fc50 = gp->f600;
        self->fc54 = gp->f604;
        self->fc55 = gp->f605;
        self->fc56 = gp->f606;
    }
    self->f30       = 0;
    self->fc6c      = -1;
    gArtGallery.f39 = 0;
    CArtGallery_SelectTool(self, self->f30);
    {
        s32 n = self->f38;
        self->fca8[n]->f4 &= ~1;
        self->fca8[n]->f4 |= 1;
        if (self->f38 != n) {
            Sound_Play(0xbd);
        }
        self->f38 = n;
    }
    gArtGallery.p->f600 = self->f38 + 1;
    Palette_LoadBgData(self->fce4 + self->f3c * 32, 16, 16);
}
}
