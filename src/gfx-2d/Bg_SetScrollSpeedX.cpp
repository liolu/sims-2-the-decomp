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
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
};

struct Elem {
    u8 pad[0x14];
    u32 flags;
    Vec2 a;
    Vec2 b;
    Fx32 c;
    u8 pad2[0x74 - 0x2c];
};

struct Slot {
    u8 hdr[8];
    Elem e[4];
};

extern "C" {
extern s32 gScreen;
extern Slot gBgLayers[];
}

static inline Elem *GetElem(s32 cur, s32 i) {
    return &gBgLayers[cur].e[i];
}

/* Gives layer layer a continuous horizontal scroll speed speed and enables its animation (flag 1). */
extern "C" void Bg_SetScrollSpeedX(s32 layer, s32 speed) {
    s32 cur                = gScreen;
    GetElem(cur, layer)->c = Fx32(speed);
    gBgLayers[cur].e[layer].flags |= 1;
}
