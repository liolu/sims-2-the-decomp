/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
extern s16 gSinTable[];
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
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

struct Elem {
    u8 pad[0x14];
    u32 flags;
    Vec2 a;
    Vec2 b;
    Fx32 c;
    u8 pad2[0x5c - 0x2c];
    Vec2 ang;
    Vec2 spd;
    Vec2 amp;
};

struct Slot {
    u8 hdr[8];
    Elem e[4];
};

extern "C" {
extern s32 gScreen;
extern Slot gBgLayers[];
}

/* Adds a sine wave to the displayed scroll of layer layerIndex: angle at +0x5C, speed at +0x64, amplitude at
 * +0x6C. */
extern "C" void Bg_ApplyWave(s32 layerIndex) {
    Elem *layer = &gBgLayers[gScreen].e[layerIndex];
    if (layer->spd.x != Fx32(0)) {
        layer->ang.x += layer->spd.x;
        layer->a.x += Cos(layer->ang.x) * layer->amp.x;
    }
    if (layer->spd.y != Fx32(0)) {
        layer->ang.y += layer->spd.y;
        layer->a.y += Sin(layer->ang.y) * layer->amp.y;
    }
}
