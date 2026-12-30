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
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u16 type;
    u8 pad1[0x78 - 0xe];
    Vec3 pos;
    u8 pad84[0xe0 - 0x84];
    u32 bits[4];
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

struct Def {
    s32 kind;
    u8 pad[0x28];
};

struct DefTable {
    u8 pad[0x21f4];
    Def defs[1];
};

extern "C" {
extern s32 gScreen;
extern List gActorLists[];
extern DefTable *gState;
Node *CListManager_GetHead(List *l);
s32 CControllerManager_HasController(void *bits, s32 id, s32 arg);
Fx32 Vec3_LengthSqShifted(const Vec3 *v, s32 sh);

/* Returns the actor nearest to origin within range; filters: wantType = type, wantId = id, wantKind = NPC state
 * (-1 = any), filter = only usable actors. */
Ent *World_FindNearestActor(void *self, Ent *origin, s32 wantType, s32 wantId, Fx32 range, s32 wantKind, s32 filter) {
    Ent *best = 0;
    Node *node;
    if (origin == 0) {
        return 0;
    }
    range = range >> 1;
    for (node = CListManager_GetHead(&gActorLists[gScreen]); node != 0; node = node->next) {
        Ent *other = node->ent;
        if (filter != 0) {
            s32 ok;
            s32 ip;
            s32 f;
            u16 type;
            u16 id;
            u16 t;
            type = other->type;
            id   = other->id;
            ok   = 1;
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
            if (ok == 0 && type != 1) {
                continue;
            }
        }
        if (other != origin && (wantType == -1 || wantType == other->type) && (wantId == -1 || wantId == other->id) &&
            (wantKind == -1 || wantKind == gState->defs[other->id].kind) &&
            CControllerManager_HasController(other->bits, 0x46, 0) == 0 &&
            CControllerManager_HasController(other->bits, 0x47, 0) == 0 &&
            CControllerManager_HasController(other->bits, 0x1e, 0) == 0 && (other->flags & 0x82) != 0x82) {
            Vec3 d    = other->Pos() - origin->Pos();
            Fx32 dist = Vec3_LengthSqShifted(&d, 1);
            if (dist < Fx32(0)) {
                dist = dist * Fx32(-0x1000);
            }
            if (dist <= range) {
                best  = other;
                range = dist;
            }
        }
    }
    return best;
}
}
