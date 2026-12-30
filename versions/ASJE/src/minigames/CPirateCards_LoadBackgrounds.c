/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 a;
    u16 b;
} A16;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} B8;
typedef struct {
    s32 v;
} Fx;

extern s32 gScreen;
extern void *gRenderer;
extern S16 data_02117560;
extern S16 data_02117558;
extern S16 data_02117550;
extern S16 data_0211755c;
extern S16 data_02117554;
extern S16 data_02117568;
extern S16 data_02117564;

void Render3D_SetVramMode(void *, u32, s32);
void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(u32);
void Bg_SetControl(s32, S16);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, A16, B8, s32);
void Bg_SetScrollSpeedX(s32, s32);
void Bg_SetWaveX(s32, Fx, Fx, Fx);
void Bg_SetWaveY(s32, Fx, Fx, Fx);
void Screen_SetBlendPlanes(s32, s32);
void Screen_SetBlendAlpha(s32, s32);
void Bg_ResetAllLayers(void);
void Bg_ClearLayerWithTile(s32, s32);
void Bg_SetScrollX(s32, s32);
void Bg_SetScrollY(s32, s32);

static inline Fx MkFx(s32 v) {
    Fx f;
    f.v = v;
    return f;
}

static inline void Swap(void) {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

static inline void Setup2(s32 idx, s32 id, s32 a2, s32 a3, s32 a4, s32 a5) {
    A16 av;
    B8 bv;
    u8 *pb;
    u16 *pa;
    pb    = (u8 *) &bv;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    pa    = (u16 *) &av;
    pa[0] = 0;
    pa[1] = 0;
    Bg_LoadFile(idx, id, a2, a3, a4, a5, av, bv, 0);
}

static inline void Setup(s32 idx, s32 id, s32 a2, s32 a3, s32 a4, s32 a5) {
    Setup2(idx, id, a2, a3, a4, a5);
}

/* Sets up both screens: background files 0x1946, 0x1948, 0x1949 on top and 0x19D9 to 0x19DF at the bottom,
 * scrolling and sea waves. */
void CPirateCards_LoadBackgrounds(CPirateCards *self) {
    self->quitting   = 0;
    self->namesDirty = 1;
    self->hudDirty   = 1;
    Swap();
    Render3D_SetVramMode(gRenderer, 4, 0);
    Swap();
    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(2, data_02117560);
    Setup(2, 0x1948, 1, 1, 1, 0x100);
    Bg_SetControl(1, data_02117558);
    Setup(1, 0x1946, 1, 1, 1, 0x100);
    Bg_SetScrollSpeedX(1, 0x10000);
    Bg_SetWaveX(1, MkFx(0x323d), MkFx(0x199), MkFx(0x64000));
    Bg_SetWaveY(1, MkFx(0x323d), MkFx(0x199), MkFx(0x64000));
    Bg_SetControl(0, data_02117550);
    Setup(0, 0x1949, 1, 1, 1, 0x100);
    Screen_SetBlendPlanes(2, 0x18);
    Screen_SetBlendAlpha(8, 8);
    Swap();
    Screen_SetVideoModeAndReset(0);
    Bg_ResetAllLayers();
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(0, data_0211755c);
    Setup(0, 0x19d9, 1, 0, 0, 0x10);
    Bg_SetControl(1, data_02117554);
    Bg_ClearLayerWithTile(1, 0);
    Setup(1, 0x19de, 1, 0, 0, 0x10);
    Bg_SetControl(2, data_02117568);
    Bg_ClearLayerWithTile(2, 0);
    Setup(2, 0x19df, 1, 0, 0, 0x10);
    Bg_SetControl(3, data_02117564);
    Setup(3, 0x19dd, 1, 0, 0, 0x100);
    Bg_SetScrollSpeedX(3, 0x10000);
    Bg_SetScrollX(1, 0x80000);
    Bg_SetScrollY(1, -0x80000);
    Bg_SetScrollY(2, -0x2a0000);
    Bg_SetWaveX(2, MkFx(0), MkFx(0x199), MkFx(0x64000));
    Bg_SetWaveY(2, MkFx(0), MkFx(0x199), MkFx(0x64000));
    Bg_SetScrollSpeedX(2, 0x10000);
    Bg_SetScrollSpeedX(1, 0x10000);
    Bg_SetWaveX(1, MkFx(0x323d), MkFx(0x199), MkFx(0x64000));
    Bg_SetWaveY(1, MkFx(0x323d), MkFx(0x199), MkFx(0x64000));
    *(volatile u16 *) 0x4000050 = 0xf10;
    Screen_SetBlendAlpha(8, 8);
    Swap();
    self->messageOpen       = 0;
    self->messageJustOpened = 0;
    self->messageShown      = 0;
    self->messageOnTop      = 0;
    self->gameOver          = 0;
}
