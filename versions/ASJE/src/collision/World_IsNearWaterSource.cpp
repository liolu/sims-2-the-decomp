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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator>>(s32 n) const {
        return Fx32(v >> n);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct Ent {
    u8 pad0[0xa];
    u16 id;
    u16 type;
    u8 pad1[0x78 - 0xe];
    Vec3 pos;
    const Vec3 &Pos() const {
        return pos;
    }
};

struct Node {
    Ent *ent;
    Node *next;
};

struct List {
    u8 pad[0x34];
};

extern "C" {
extern s32 gScreen;
extern List gActorLists[];
Node *CListManager_GetHead(List *l);
Fx32 Vec3_LengthSqShifted(const Vec3 *v, s32 sh);

/* Returns 1 if actor origin is within range range of a water point (toilet, shower, sink, objects 0x60, 0x61,
 * 0x65, 0xB1); used to refill the water gun (State+0x18 = 100). */
s32 World_IsNearWaterSource(void *self, Ent *origin, Fx32 range) {
    Node *node;
    if (origin == 0) {
        return 0;
    }
    range = range >> 1;
    for (node = CListManager_GetHead(&gActorLists[gScreen]); node != 0; node = node->next) {
        Ent *other;
        s32 ok;
        s32 ip;
        s32 f;
        u16 type;
        u16 id;
        u16 t;
        other = node->ent;
        type  = other->type;
        id    = other->id;
        ok    = 1;
        if (type != 2 && type != 13) {
            ip = 0;
            if (type == 11) {
                f = 1;
                t = id + 0xFF06;
                if (t <= 5) {
                    if ((1 << t) & 0x23) {
                        f = 0;
                    }
                }
                if (f != 0) {
                    ip = 1;
                }
            }
            if (ip == 0) {
                ok = 0;
            }
        }
        if ((ok != 0 || type == 1) && other != origin && type == 11 &&
            ((id >= 0xd1 && id <= 0xe8) || (id >= 0xb9 && id <= 0xd0) || (id >= 0xe9 && id <= 0xf4) || id == 0x61 ||
             id == 0x65 || id == 0x60 || id == 0xb1)) {
            Vec3 d    = other->Pos() - origin->Pos();
            Fx32 dist = Vec3_LengthSqShifted(&d, 1);
            if (dist < Fx32(0)) {
                dist = dist * Fx32(-0x1000);
            }
            if (dist <= range) {
                return 1;
            }
        }
    }
    return 0;
}
}
