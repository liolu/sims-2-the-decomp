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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
        return *this;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(Fx32 ax, Fx32 ay, Fx32 az) :
        x(ax),
        y(ay),
        z(az) {}
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Cam {
    Vec3 pos;
    Vec3 tgt;
    u8 pad18[0x64 - 0x18];
    u8 dirty;
    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
    void Move(const Vec3 &p) {
        SetPos(p);
    }
};

struct Self {
    u8 pad0[0x5c];
    Vec3 from;
    Vec3 to;
    u8 pad74[0x78 - 0x74];
    u16 mode;
    u16 timer;
    u8 pad7c[0x82 - 0x7c];
    u8 zoomed;
};

extern "C" {
extern Cam gCamera;
}

/* Moves the camera over 20 frames between the far shot (+0x5C) and the face shot (+0x68) according to +0x78: 1
 * zooms in, 2 zooms out; +0x82 = zoom active. */
extern "C" void CCreateASim_UpdateCameraZoom(Self *self) {
    Fx32 dt(0x14000);
    Fx32 dy    = self->from.y - self->to.y;
    Fx32 dz    = self->from.z - self->to.z;
    Fx32 stepY = dy / dt;
    Fx32 stepZ = dz / dt;
    if (self->mode == 1) {
        stepY *= Fx32(-0x1000);
        stepZ *= Fx32(-0x1000);
    }
    self->timer--;
    if (self->timer != 0) {
        Vec3 p(gCamera.GetPos().x, gCamera.GetPos().y + stepY, gCamera.GetPos().z + stepZ);
        gCamera.Move(p);
        return;
    }
    if (self->mode == 1) {
        gCamera.SetPos(self->to);
        self->zoomed = 1;
    } else {
        gCamera.SetPos(self->from);
        self->zoomed = 0;
    }
    self->mode  = 0;
    self->timer = 0x14;
}
