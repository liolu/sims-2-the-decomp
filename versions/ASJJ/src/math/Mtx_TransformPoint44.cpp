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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
};

struct Vec3 {
    Fx32 x, y, z;
};

struct Mtx43 {
    Fx32 _00, _01, _02;
    Fx32 _10, _11, _12;
    Fx32 _20, _21, _22;
    Fx32 _30, _31, _32;
};

struct Mtx44;

extern "C" {
void MTX_Copy44To43_(const Mtx44 *src, Mtx43 *dst);

/* Multiplies a Vec3 point by a 4x4 matrix, translation included: out = result, matrix = matrix, v = point. */
void Mtx_TransformPoint44(Vec3 *out, const Mtx44 *matrix, const Vec3 *v) {
    Mtx43 affine;
    out->x.v = 0;
    out->y.v = 0;
    out->z.v = 0;
    MTX_Copy44To43_(matrix, &affine);
    s32 x    = v->x.v;
    s32 y    = v->y.v;
    s32 z    = v->z.v;
    out->x.v = (s32) (((s64) x * affine._00.v + (s64) y * affine._10.v + (s64) z * affine._20.v) >> 12);
    out->x += Fx32(affine._30);
    out->y.v = (s32) (((s64) x * affine._01.v + (s64) y * affine._11.v + (s64) z * affine._21.v) >> 12);
    out->y += Fx32(affine._31);
    out->z.v = (s32) (((s64) x * affine._02.v + (s64) y * affine._12.v + (s64) z * affine._22.v) >> 12);
    out->z += Fx32(affine._32);
}
}
