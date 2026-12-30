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
struct W {
    s32 v;
    W() {}
    W(s32 x) :
        v(x) {}
    W &operator=(W b) {
        v = b.v;
        return *this;
    }
};
typedef struct {
    u8 p[0x24];
    W f24;
    W f28;
    s32 f2c;
} Obj;
typedef struct {
    u8 p[0x28];
    void *f28;
    void *f2c;
} Cam;

extern C16 data_02131a84;
extern C16 data_02131a88;
extern s32 gScreen;
extern u8 data_027e00fc[];
extern Cam gPerspectiveBg;
extern W gAngleZero;

extern "C" {
void Text_SaveLayer(void);
void Text_SaveFont(void);
void Screen_SetVideoModeAndReset(s32);
void Text_SetLayer(C16);
void Bg_SetControl(s32, C16);
void Bg_ClearLayerByControl(C16 *);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
void Bg_SetPerspectiveYaw(Cam *, W, s32);
void Bg_SetPerspectivePitch(Cam *, W, s32);
void Bg_SetPerspectiveDistance(Cam *, W);
void Bg_StartPerspective(Cam *);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void Music_Play(s32);

static inline void Show(s32 id) {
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
    Bg_LoadFile(1, id, 0, 0, 0, 0x100, p, q, 0);
}

/* Opens the end credits: rotating perspective background, fonts and inks, speed of one line per unit, image 0xBD3
 * on the other screen and music 0x17. */
void CCreditsMenu_Start(Obj *self) {
    struct {
        C16 b;
        C16 c;
        C16 d;
    } f;

    Text_SaveLayer();
    Text_SaveFont();
    f.b = data_02131a84;
    Screen_SetVideoModeAndReset(3);
    f.c = f.b;
    f.c.v |= 0x80;
    f.c.v &= ~0xc000;
    Text_SetLayer(f.c);
    Bg_SetControl(3, f.b);
    Bg_ClearLayerByControl(&f.c);
    Text_LoadInkPalettes(0x23, 0x24, 6, 0x25, 0);
    self->f28          = W(0x1000);
    self->f24          = W(0);
    self->f2c          = 0;
    gPerspectiveBg.f28 = data_027e00fc;
    gPerspectiveBg.f2c = (u8 *) 0x4000030 + (gScreen << 12);
    Bg_SetPerspectiveYaw(&gPerspectiveBg, gAngleZero, 0);
    Bg_SetPerspectivePitch(&gPerspectiveBg, W(0), 0);
    Bg_SetPerspectiveDistance(&gPerspectiveBg, W(0x60000));
    Bg_StartPerspective(&gPerspectiveBg);
    f.d = data_02131a88;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Screen_SetVideoModeAndReset(0);
    Bg_SetControl(1, f.d);
    Show(0xbd3);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Music_Play(0x17);
}
}
