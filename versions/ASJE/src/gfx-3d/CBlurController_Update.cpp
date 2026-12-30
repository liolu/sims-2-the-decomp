/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
    Vec3(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    Vec3 &operator+=(const Vec3 &b) {
        x.v += b.x.v;
        y += b.y;
        z += b.z;
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        Fx32 nz = z - b.z;
        Fx32 ny = y - b.y;
        Fx32 nx = x - b.x;
        return Vec3(nx.v, ny.v, nz.v);
    }
    Vec3 operator*(const Fx32 &s) const {
        Fx32 nx = x * s;
        Fx32 ny = y * s;
        Fx32 nz = z * s;
        return Vec3(nx.v, ny.v, nz.v);
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Mtx44;

extern "C" {
void Vec3_CopyCtor(Vec3 *, const Vec3 *);
void Rot3_CopyCtor(Vec3 *, const Vec3 *);
void Mtx_CtorEmpty(Mtx44 *);
void MTX_Identity44_(Mtx44 *);
void MTX_ScaleApply44(Mtx44 *, Mtx44 *, s32, s32, s32);
void Mtx_SetRotation(Mtx44 *, Vec3 *);
Vec3 Mtx_TransformPoint44(Mtx44 *, const Vec3 &);
void Vec3_Normalize(Vec3 *);
}

struct Mtx44 {
    s32 m[4][4];
    void Identity() {
        MTX_Identity44_(this);
    }
    void Scale(const Vec3 &s) {
        MTX_ScaleApply44(this, this, s.x.v, s.y.v, s.z.v);
    }
    void Rotate(Vec3 *r) {
        Mtx_SetRotation(this, r);
    }
    void SetTrans(const Vec3 &p) {
        m[3][0] = p.x.v;
        m[3][1] = p.y.v;
        m[3][2] = p.z.v;
    }
};

struct Xform {
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    Mtx44 mtx;
    u8 dirty;

    Xform(const Vec3 &p, const Vec3 &r, const Vec3 &s) {
        Vec3_CopyCtor(&pos, &p);
        Rot3_CopyCtor(&rot, &r);
        Vec3_CopyCtor(&scale, &s);
        Mtx_CtorEmpty(&mtx);
        dirty = 1;
    }
    const Vec3 &GetPos() const {
        return pos;
    }
    const Vec3 &GetScale() const {
        return scale;
    }
    Mtx44 *GetMtx() {
        if (dirty == 1) {
            dirty = 0;
            mtx.Identity();
            mtx.Scale(GetScale());
            mtx.Rotate(&rot);
            mtx.SetTrans(GetPos());
        }
        return &mtx;
    }
};

struct Ent {
    u8 pad0[0x78];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    Mtx44 mtx;
    u8 dirty;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
};

struct Obj {
    void *vt;
    Ent *ent;
    u8 pad8[0x28 - 0x8];
    Ent *target;
    Vec3 off;
    Fx32 dist;
    const Fx32 &GetDist() const {
        return dist;
    }
};

struct Cam {
    Vec3 pos;
};

static inline Vec3 Id(const Vec3 &v) {
    return v;
}

extern "C" {
extern Cam gCamera;

/* Places the blur actor near the target (+0x28): local offset +0x2C rotated with it, then moved toward the camera
 * by distance +0x38. */
void CBlurController_Update(Obj *self) {
    Ent *t         = self->target;
    const Vec3 &tp = t->pos;
    Vec3 pos       = Id(tp);
    Xform xf(Vec3(0, 0, 0), t->rot, t->scale);
    Vec3 dir(0, 0, 0);
    pos += Mtx_TransformPoint44(xf.GetMtx(), self->off);
    dir = gCamera.pos - pos;
    Vec3_Normalize(&dir);
    pos += dir * self->GetDist();
    self->ent->SetPos(pos);
}
}
