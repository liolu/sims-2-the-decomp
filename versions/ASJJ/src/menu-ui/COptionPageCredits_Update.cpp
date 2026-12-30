/* compiler: 1.2/sp2p3 */
#include "m2c.h"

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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 Add(const Fx32 &b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    s32 Int() const {
        return v >> 16;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

typedef struct {
    u8 p[0xc];
    Fx32 pos;
    Fx32 speed;
    s32 line;
} Obj;
typedef struct {
    u8 p[0x28];
    void *f28;
    void *f2c;
} Cam;
typedef struct {
    u8 b0 : 2;
    u8 held : 1;
    u8 b3 : 5;
    u8 pad1[0x2a - 1];
    u16 x;
    u16 y;
} Touch;

extern "C" {
extern s16 gSinTable[];
extern Fx32 data_0213df40;
extern u32 data_0213df3c;
extern Fx32 gAngleZero;
extern Fx32 gAngle360Deg;
extern Fx32 gAngle90Deg;
extern Fx32 gAngle45Deg;
extern Fx32 gAngle5Deg;
extern Cam gPerspectiveBg;
extern Touch *gStylus;
void COptionPageCredits_DrawLine(Obj *, s32);
s32 FX_Sqrt(s32);
s32 FX_Atan2(s32, s32);
void Bg_SetPerspectiveYaw(Cam *, Fx32, s32);
void Bg_SetPerspectivePitch(Cam *, Fx32, s32);
void Bg_SetPerspectivePosition(Cam *, Fx32, Fx32);
void Bg_UpdatePerspective(Cam *);
}

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(gSinTable[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(gSinTable[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}
static inline Fx32 Sqrt(Fx32 a) {
    return Fx32(FX_Sqrt(a.v));
}
static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(FX_Atan2(y.v, x.v));
}
static inline Fx32 Wrap(Fx32 a) {
    while (a.v < gAngleZero.v) {
        a.v += gAngle360Deg.v;
    }
    while (a.v > gAngle360Deg.v) {
        a.v -= gAngle360Deg.v;
    }
    return a;
}

/* Scrolls the options credits; the stylus held inside the frame changes the plane angle, and its tilt depends on
 * the distance to the center (0x94, 0x6D). */
extern "C" void COptionPageCredits_Update(Obj *self) {
    Fx32 newPos = self->pos + self->speed;
    u32 line    = newPos.Int();

    /* function static: Fx32 angle = gAngleZero (value, then its guard flag) */
    if (!(data_0213df3c & 1)) {
        data_0213df40.v = gAngleZero.v;
        data_0213df3c |= 1;
    }
    if (line != self->line) {
        if (self->speed < Fx32(0)) {
            COptionPageCredits_DrawLine(self, line + 0x10);
        } else {
            COptionPageCredits_DrawLine(self, line);
        }
    }
    if (gStylus->held) {
        s32 x = gStylus->x;
        s32 y = gStylus->y;
        if (x > 0x31 && x < 0xf7 && y >= 0x22 && y <= 0xb8) {
            s32 dx        = x - 0x94;
            s32 dy        = y - 0x6d;
            Fx32 len      = Sqrt(Fx32((dy * dy + dx * dx) << 12));
            Fx32 dist     = len / Fx32(0x4b000);
            data_0213df40 = Wrap(Atan2(Fx32(dy << 12), Fx32(dx << 12)).Add(gAngle90Deg));
            if (dist > Fx32(0x1000)) {
                dist = Fx32(0x1000);
            }
            Bg_SetPerspectivePitch(&gPerspectiveBg, dist * Fx32(gAngle5Deg.v * -2).Add(gAngle45Deg), 0);
        }
    }
    self->pos  = newPos;
    self->line = line;
    Bg_SetPerspectiveYaw(&gPerspectiveBg, data_0213df40, 0);
    Bg_SetPerspectivePosition(
        &gPerspectiveBg, Fx32(0x80000) + Cos(data_0213df40) * Fx32(-0x14000) + Sin(data_0213df40) * Fx32(-0xc000),
        self->pos + Fx32(0x53000) + Cos(data_0213df40) * Fx32(-0xc000) - Sin(data_0213df40) * Fx32(-0x14000));
    Bg_UpdatePerspective(&gPerspectiveBg);
}
