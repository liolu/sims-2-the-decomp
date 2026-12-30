/* compiler: 1.2/sp2p3 */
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

extern "C" s32 FX_Div(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
};

struct W {
    s32 v;
    W() {}
    W(s32 x) :
        v(x) {}
};

struct Spr {
    u8 pad[0x14];
    u32 f14;
    u8 pad2[0x50 - 0x18];
    Fx32 x;
    Fx32 y;
};

struct Obj {
    Fx32 f0;
    Fx32 f4;
    Fx32 f8;
    Fx32 fc;
    u8 pad10[2];
    u8 f12;
    u8 pad13;
    Fx32 f14;
    s32 f18;
    u8 pad1c[0x2c - 0x1c];
    Spr *s2c;
    u8 pad30[0x3c - 0x30];
    Spr *s3c;
    u8 pad40[0x4c - 0x40];
    s32 f4c[4];
    s32 f5c;
};

typedef struct {
    u8 p[0x28];
    void *f28;
    void *f2c;
} Cam;

extern "C" {
extern s32 gScreen;
extern C16 data_ov009_0214bb6c;
extern C16 data_ov009_0214bb70;
extern C16 data_ov009_0214bb74;
extern C16 data_ov009_0214bb78;
extern C16 data_ov009_0214bb7c;
extern u8 data_ov009_0214bb80[];
extern void *data_027e20cc;
extern Fx32 gFxPi;
extern Cam gPerspectiveBg;
extern u8 data_027e00fc[];
void Bg_DetectorHBlank(void);

void Oam_ResetTilesCopy(s32);
void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, C16);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void Palette_LoadBgData(void *, s32, s32);
void Bg_FillTile(s32, s32, s32);
void Bg_FillMapRect(s32, s32, s32, s32, s32, s32);
Spr *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(Spr *, s32);
void MetalDetector_AddSprite(Obj *, Spr *);
void Bg_SetPerspectivePitch(Cam *, W, s32);
void Bg_SetPerspectiveDistance(Cam *, W);
void Bg_StartPerspectiveWithHandler(Cam *, void (*)(void));
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
void Text_SetFont(s32, s32, s32);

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

static inline void Show2(s32 bg, s32 id) {
    Show(bg, id);
}

static inline void Show3(s32 bg, s32 id) {
    Show2(bg, id);
}

static inline void SetPos(Spr **s) {
    (*s)->x = Fx32(0x45000);
    (*s)->y = Fx32(0x4e000);
}

/* Loads the detector backgrounds (files 0x9DB, 0x13A5 to 0x13A7), sets windows and blending, creates the energy
 * needle and starts the ground perspective. */
void MetalDetector_InitDisplay(Obj *display) {
    Spr *needle;
    s32 i;

    Oam_ResetTilesCopy(1);
    Screen_SetVideoModeAndReset(1);
    Screen_SetDisplayBits(0xb000);
    *(u32 *) (0x4000000 + (gScreen << 12)) |= 0x800000;
    Bg_SetControl(3, data_ov009_0214bb6c);
    Show3(3, 0x9db);
    Bg_SetControl(0, data_ov009_0214bb70);
    Show3(0, 0x13a5);
    Bg_SetControl(1, data_ov009_0214bb74);
    Show3(1, 0x13a7);
    Bg_SetControl(1, data_ov009_0214bb7c);
    Show3(1, 0x13a6);
    Bg_SetControl(2, data_ov009_0214bb78);
    Palette_LoadBgData(data_ov009_0214bb80, 0xf0, 1);
    Bg_FillTile(2, 0x1c2, 0xf0);
    Bg_FillMapRect(2, 0, 0, 0x20, 0x20, 0x1c2);
    *(u16 *) 0x4001048 = 0x3d;
    *(u16 *) 0x400104a = 0x3f0b;
    *(u32 *) 0x4001000 |= 0x2000;
    *(u16 *) 0x4001050 = 0x1844;
    *(u16 *) 0x4001052 = 0x808;
    display->f5c       = 0;
    needle             = Mem_New(0x74, 0, 4);
    if (needle != 0) {
        needle = CActorSprite_CtorAlloc(needle, 0);
    }
    MetalDetector_AddSprite(display, needle);
    needle->f14 = (needle->f14 & ~0xc00) | 0x400;
    SetPos(&display->s2c);
    SetPos(&display->s3c);
    data_027e20cc      = (u8 *) 0x4000030 + (gScreen << 12);
    display->f14       = Fx32(0);
    display->f18       = 0;
    display->f8        = Fx32(0);
    display->f0        = Fx32(0);
    display->f4        = Fx32(0);
    display->fc        = gFxPi / Fx32(0x5000) / Fx32(0x14000);
    gPerspectiveBg.f28 = data_027e00fc;
    gPerspectiveBg.f2c = (u8 *) 0x4000030 + (gScreen << 12);
    Bg_SetPerspectivePitch(&gPerspectiveBg, W(0), 0);
    Bg_SetPerspectiveDistance(&gPerspectiveBg, W(0x60000));
    Bg_StartPerspectiveWithHandler(&gPerspectiveBg, Bg_DetectorHBlank);
    Text_LoadInkPalettes(1, 4, 6, 5, 1);
    Text_SetFont(2, 0, 0);
    for (i = 0; i < 4; i++) {
        display->f4c[i] = 0;
    }
    display->f12 = 0;
}
}
