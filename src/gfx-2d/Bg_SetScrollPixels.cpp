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
    u8 pad[0x1C];
    u32 flags;
    Vec2 a;
    Vec2 b;
    u8 pad2[0x74 - 0x30];
};

struct Slot {
    Elem e[4];
    u8 pad[8];
};

extern "C" {
extern s32 gScreen;
extern Slot gBgLayers[];
}

static inline Elem *GetElem(s32 cur, s32 i) {
    return &gBgLayers[cur].e[i];
}

/* Sets the scroll of layer layer to x, y pixels on the current screen. */
extern "C" void Bg_SetScrollPixels(s32 layer, s32 x, s32 y) {
    s32 cur                  = gScreen;
    GetElem(cur, layer)->b.x = Fx32(x << 16);
    GetElem(cur, layer)->b.y = Fx32(y << 16);
    GetElem(cur, layer)->a.x = Fx32(x << 16);
    GetElem(cur, layer)->a.y = Fx32(y << 16);
    gBgLayers[cur].e[layer].flags |= 0x500;
}
