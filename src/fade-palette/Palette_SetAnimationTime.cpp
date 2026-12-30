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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    s32 Int() const {
        return v >> 12;
    }
};

struct Key {
    Fx32 time;
    u8 idx;
    u8 pad[3];
};

struct Tbl {
    u8 count;
    u8 stride;
    u8 pad[2];
    Key k[1];
};

struct Pal {
    Tbl *tbl;
    u16 *dst;
    u16 *src;
    Fx32 t;
    Fx32 speed;
    u8 on;
};

extern "C" {

/* Computes the colors of animation anim at time animTime (0 to 0x1000) between two keys; force forces the
 * computation. */
void Palette_SetAnimationTime(Pal *anim, Fx32 animTime, s32 force) {
    s32 i;
    s32 j;
    u16 *fromKey;
    u16 *toKey;
    Fx32 ratio;

    if (animTime == anim->t && force == 0) {
        return;
    }
    anim->t = animTime;
    i       = 0;
    while (anim->tbl->k[i + 1].time < anim->t) {
        i++;
    }
    fromKey = anim->src + anim->tbl->stride * anim->tbl->k[i].idx;
    toKey   = anim->src + anim->tbl->stride * anim->tbl->k[i + 1].idx;
    ratio   = (anim->t - anim->tbl->k[i].time) / (anim->tbl->k[i + 1].time - anim->tbl->k[i].time);
    for (j = 0; j < anim->tbl->count; j++) {
        s32 db       = ((toKey[j] & 0x7c00) >> 10) - ((fromKey[j] & 0x7c00) >> 10);
        s32 dr       = (toKey[j] & 0x1f) - (fromKey[j] & 0x1f);
        s32 dg       = ((toKey[j] & 0x3e0) >> 5) - ((fromKey[j] & 0x3e0) >> 5);
        s32 b        = ((fromKey[j] & 0x7c00) >> 10) + (Fx32(db << 12) * ratio).Int();
        s32 r        = (fromKey[j] & 0x1f) + (Fx32(dr << 12) * ratio).Int();
        s32 g        = ((fromKey[j] & 0x3e0) >> 5) + (Fx32(dg << 12) * ratio).Int();
        anim->dst[j] = ((b << 10) & 0x7c00) | ((r & 0x1f) | ((g << 5) & 0x3e0));
    }
}
}
