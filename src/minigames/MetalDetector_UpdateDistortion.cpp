/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Div(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator+=(const Fx32 &b) {
        v += b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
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
    bool operator<(const Fx32 &b) const {
        return v < b.v;
    }
};

/* Per-scanline values of the wave effect */
struct Row {
    u16 blend;
    u16 alpha;
    s16 ofs;
};

/* Copy request, run at the next v-blank by Game_OnVBlank */
struct Xfer {
    void *src;
    void *dst;
    u16 size;
    u8 x;
    u8 type;
};

struct Obj {
    u8 pad[0x14];
    Fx32 phase;
    s32 level;
};

extern "C" {
extern s16 gSinTable[];
extern s32 data_02139f40;
extern Xfer data_02139f44[];
extern Row data_027e0cfc[];
extern const u16 data_ov009_0214c060[];
extern Row data_ov009_0214c224[];
}

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(gSinTable[(Idx(a) >> 4) * 2]);
}
static inline void SetOfs(Row *r, Fx32 a) {
    r->ofs = a.v >> 12;
}
static inline void AddXfer(void *src, void *dst, u16 size, u8 x, u8 type) {
    Xfer *e = &data_02139f44[data_02139f40++];
    e->src  = src;
    e->dst  = dst;
    e->size = size;
    e->x    = x;
    e->type = type;
}

/* Prepares, for 88 screen lines, the wavy offset and color blending of the detector picture; amplitude and speed
 * follow the depth gap +0x18. */
extern "C" void MetalDetector_UpdateDistortion(Obj *display) {
    const Fx32 t    = Fx32(display->level << 12) / Fx32(0x80000);
    const Fx32 edge = (Fx32(0x1000) - t) * (Fx32(0x9000) - Fx32(0x1000)) + Fx32(0x1000);
    Fx32 speed      = t * (Fx32(0x2000) - Fx32(0x800)) + Fx32(0x800);
    Fx32 amp        = t * (Fx32(0x20000) - Fx32(0)) + Fx32(0);
    s32 i;

    for (i = 0; i < 0x58; i++) {
        Row *row = &data_ov009_0214c224[i];
        Fx32 h   = Fx32(0xa000) * Sin(Fx32(0x999) * Fx32(i << 12) - display->phase);

        if (h < edge) {
            row->blend = data_ov009_0214c060[0];
            row->alpha = 0xc04;
        } else {
            Fx32 r  = (h - edge) * Fx32(0x4000) / (Fx32(0xa000) - edge);
            s32 idx = (r.v >> 12) + 1;
            if (idx > 4) {
                idx = 4;
            }
            row->blend = data_ov009_0214c060[idx];
            row->alpha = 0x40c;
        }
        SetOfs(row, amp * Sin(Fx32(0x999) * Fx32(i << 12) - display->phase));
    }
    display->phase += speed;
    AddXfer(data_ov009_0214c224, data_027e0cfc, 0x210, 0x20, 4);
}
