/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} C16;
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
    u8 p[4];
    u32 f4;
} Sub;
typedef struct {
    u8 p[8];
    Sub *s;
    W fc;
    W f10;
    s32 f14;
} Obj;
typedef struct {
    u8 p[0x28];
    void *f28;
    void *f2c;
} Cam;

extern C16 data_0211e344;
extern s32 gScreen;
extern u8 data_027e00fc[];
extern Cam gPerspectiveBg;
extern W gAngleZero;

extern "C" {
void Text_SaveLayer(void);
void Text_SaveFont(void);
void Text_SetLayer(C16);
void Bg_SetControl(s32, C16);
void Bg_ClearLayerByControl(C16 *);
void Bg_SetPerspectiveYaw(Cam *, W, s32);
void Bg_SetPerspectivePitch(Cam *, W, s32);
void Bg_SetPerspectiveDistance(Cam *, W);
void Bg_StartPerspective(Cam *);
void Bg_HideLayer(s32);

/* Opens the options credits page: prepares the perspective background on layer 3 and a display window from x 0x31
 * to 0xF7 and y 0x22 to 0xB8. */
void COptionPageCredits_Open(Obj *self) {
    struct {
        C16 c;
        C16 b;
    } f;

    Text_SaveLayer();
    Text_SaveFont();
    f.b = data_0211e344;
    f.c = f.b;
    f.c.v |= 0x80;
    f.c.v &= ~0xc000;
    Text_SetLayer(f.c);
    Bg_SetControl(3, f.b);
    Bg_ClearLayerByControl(&f.c);
    self->f10          = W(0x1000);
    self->fc           = W(0);
    self->f14          = 0;
    gPerspectiveBg.f28 = data_027e00fc;
    gPerspectiveBg.f2c = (u8 *) 0x4000030 + (gScreen << 12);
    Bg_SetPerspectiveYaw(&gPerspectiveBg, gAngleZero, 0);
    Bg_SetPerspectivePitch(&gPerspectiveBg, W(0), 0);
    Bg_SetPerspectiveDistance(&gPerspectiveBg, W(0x4c000));
    Bg_StartPerspective(&gPerspectiveBg);
    *(volatile u16 *) 0x4001048 = 0x3f;
    *(volatile u16 *) 0x400104a = 0x37;
    *(volatile u16 *) 0x4001040 = 0x31f7;
    *(volatile u16 *) 0x4001044 = 0x22b8;
    *(volatile u32 *) 0x4001000 |= 0x2000;
    Bg_HideLayer(0);
    self->s->f4 |= 1;
}
}
