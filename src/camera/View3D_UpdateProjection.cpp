/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 FX_Div(s32, s32);
extern s16 gSinTable[];
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator+(Fx32 b) const {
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
};

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(gSinTable[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(gSinTable[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}
static inline Fx32 Tan(const Fx32 &a) {
    return Sin(a) / Cos(a);
}

struct Mtx44 {
    Fx32 m[4][4];
};

struct Cam {
    u8 pad0[0xb0];
    Mtx44 proj;
    u8 padf0[0x170 - 0xf0];
    Fx32 nearZ;
    Fx32 farZ;
    Fx32 fovy;
    Fx32 fovx;
    u32 flags;
    u8 pad184[0x194 - 0x184];
    Fx32 w;
    Fx32 h;
    u8 pad19c[0x1ac - 0x19c];
    u8 ortho;
};

extern "C" {
void View3D_UpdateFov(Cam *);
void MI_Zero64B(Mtx44 *);

/* Recomputes the projection matrix (+0xB0) if marked dirty: perspective, or orthographic if byte +0x1AC is non
 * zero. */
void View3D_UpdateProjection(Cam *view) {
    if (((view->flags << 29) >> 31) == 0) {
        return;
    }
    if (view->ortho == 0) {
        view->flags &= ~4;
        View3D_UpdateFov(view);
        MI_Zero64B(&view->proj);
        Fx32 sx            = Fx32(0x1000) / Tan(view->fovy / Fx32(0x2000));
        Fx32 sy            = Fx32(0x1000) / Tan(view->fovx / Fx32(0x2000));
        Fx32 q             = view->farZ / (view->farZ - view->nearZ);
        view->proj.m[0][0] = sx;
        view->proj.m[1][1] = sy;
        view->proj.m[2][2] = -q;
        view->proj.m[3][2] = -q * view->nearZ;
        view->proj.m[2][3] = -Fx32(0x1000);
    } else {
        view->proj.m[0][0] = -(Fx32(0x2000) / view->w);
        view->proj.m[1][1] = Fx32(0x2000) / view->h;
        view->proj.m[2][2] = Fx32(0x2000) / (view->farZ - view->nearZ);
        view->proj.m[3][2] = -((view->farZ + view->nearZ) / (view->farZ - view->nearZ));
        view->proj.m[3][3] = Fx32(0x1000);
    }
}
}
