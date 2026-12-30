/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Div(s32, s32);
extern "C" void Bg_ApplyWave(s32 i);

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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2() {}
    Vec2(s32 ax, s32 ay) {
        x.v = ax;
        y.v = ay;
    }
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Vec2 operator+(const Vec2 &b) const {
        Fx32 ny = y + b.y;
        Fx32 nx = x + b.x;
        return Vec2(nx.v, ny.v);
    }
    Vec2 &operator+=(const Vec2 &b) {
        *this = *this + b;
        return *this;
    }
};

struct Elem {
    u8 pad[0x14];
    volatile u32 flags;
    Vec2 a;
    Vec2 b;
    Vec2 vel;
    Vec2 tgt;
    u16 count;
    s16 rot;
    s16 rotSpd;
    s16 min;
    s16 max;
    s16 s42;
    s16 s44;
    u8 pad2[0x74 - 0x46];
};

struct Slot {
    u32 flags;
    u8 pad[4];
    Elem e[4];
};

extern "C" {
extern s32 gScreen;
extern Slot gBgLayers[];
}

/* Each frame, advances scrolling, zoom, rotation and wave of the four layers of the current screen (state
 * gBgLayers, 0x74 bytes per layer). */
extern "C" void Bg_Update(void) {
    s32 i;

    if (gBgLayers[gScreen].flags & 4) {
        return;
    }
    for (i = 0; i < 4; i++) {
        Elem *layer = &gBgLayers[gScreen].e[i];
        if (layer->flags & 0x4f) {
            if (layer->flags & 1) {
                if (layer->count != 0) {
                    if (layer->count == 1) {
                        layer->b.x = layer->tgt.x;
                        layer->b.y = layer->tgt.y;
                        layer->flags &= ~1;
                    } else {
                        layer->b.x += (layer->tgt.x - layer->b.x) / Fx32(layer->count << 12);
                        layer->b.y += (layer->tgt.y - layer->b.y) / Fx32(layer->count << 12);
                    }
                    layer->count--;
                } else {
                    layer->b += layer->vel;
                }
            }
            layer->a.x = layer->b.x;
            layer->a.y = layer->b.y;
            if (layer->flags & 0x40) {
                Bg_ApplyWave(i);
            }
            if (layer->flags & 4) {
                layer->rot += layer->rotSpd;
                if (layer->rotSpd > 0) {
                    if (layer->rot >= layer->max) {
                        layer->rot = layer->max;
                        if (layer->min != layer->max) {
                            layer->rotSpd = -layer->rotSpd;
                        }
                    }
                } else if (layer->rotSpd < 0) {
                    if (layer->rot <= layer->min) {
                        layer->rot = layer->min;
                        if (layer->min != layer->max) {
                            layer->rotSpd = -layer->rotSpd;
                        }
                    }
                }
                layer->flags |= 8;
            }
            if (layer->flags & 2) {
                layer->s42 += layer->s44;
                layer->flags |= 8;
            }
            if (layer->flags & 8) {
                layer->flags &= ~8;
            }
            layer->flags |= 0x500;
        }
    }
}
