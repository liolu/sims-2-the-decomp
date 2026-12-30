/* compiler: 1.2/sp2p3 */

typedef unsigned char u8;
typedef long s32;
typedef unsigned long u32;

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
    u8 unk_00[0x1C];
    u32 flags;
    Fx32 a_y;
    u32 unk_24;
    Fx32 b_y;
    u8 unk_2C[0x74 - 0x2C];
};

struct Slot {
    Elem e[4];
    u8 unk_1D0[8];
};

extern "C" {
extern s32 gScreen;
extern Slot gBgLayers[];
}

static inline Elem *GetElem(s32 cur, s32 i) {
    return &gBgLayers[cur].e[i];
}

/* Sets the horizontal scroll of layer layer to scrollX, in 16.16 fixed point (0x10000 = one pixel). */
extern "C" void Bg_SetScrollX(s32 layer, s32 scrollX) {
    s32 cur                  = gScreen;
    GetElem(cur, layer)->b_y = Fx32(scrollX);
    GetElem(cur, layer)->a_y = Fx32(scrollX);
    gBgLayers[cur].e[layer].flags |= 0x500;
}
