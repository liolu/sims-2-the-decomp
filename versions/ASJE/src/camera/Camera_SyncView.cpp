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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Vec2 {
    Fx32 x, y;
};

extern "C" void Mtx_SetRotation(void *mtx, const Vec3 *rot);

struct Obj {
    Vec3 a0;
    Vec3 c0c;
    u8 pad18[0x70 - 0x18];
    Fx32 f70;
    Vec2 s74;
    Vec3 v7c;
    Vec3 b88;
    Vec3 v94;
    u8 padA0[0xAC - 0xA0];
    Vec3 ac;
    u8 b8[0x1F8 - 0xB8];
    Vec2 s1f8;
    Fx32 f200;
    u8 pad204[4];
    s32 flags;
    void SetAc(const Vec3 &p) {
        if (!(p == ac)) {
            ac = p;
            Mtx_SetRotation(b8, &p);
            flags = -1;
        }
    }
    void SetS(Fx32 x, Fx32 y) {
        if (s1f8.x.v != x.v || s1f8.y.v != y.v) {
            s1f8.x.v = x.v;
            s1f8.y.v = y.v;
            flags    = -1;
        }
    }
};

extern "C" {

/* Copies the camera position, angles, field of view and settings into its 3D view (+0x88) and marks the matrices
 * for recompute if a value changed. */
void Camera_SyncView(Obj *camera) {
    if (camera->b88 != camera->a0) {
        camera->b88 = camera->a0;
        camera->flags |= 8;
    }
    const Vec3 &q = camera->c0c;
    camera->SetAc(q);
    if (camera->v94 != camera->v7c) {
        camera->v94 = camera->v7c;
        camera->flags |= 8;
    }
    camera->SetS(camera->s74.x, camera->s74.y);
    if (camera->f70 != camera->f200) {
        camera->f200  = camera->f70;
        camera->flags = -1;
    }
}
}
