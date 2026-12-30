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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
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

struct Near {
    Ent *ent;
    Fx32 dist;
    s32 unk8;
    u8 next;
};

struct NearList {
    Near e[32];
    u8 count;
    u8 head;
};

inline Fx32 HalfSq(const Fx32 &a) {
    s32 x = a.v;
    return Fx32((s32) (((s64) x * x) >> 13));
}

extern "C" {
extern s32 gScreen;
extern List gActorLists[];
Node *CListManager_GetHead(List *l);
Fx32 Vec3_LengthSqShifted(const Vec3 *v, s32 sh);

/* Collects up to 32 entities within `range` of `target` into `out`, linked by increasing distance. */
/* Fills list with up to 32 actors within range range of actor target, nearest first; wantType = wanted type,
 * wantId = wanted id, -1 = any. */
void World_ListActorsByDistance(void *self, Ent *target, Fx32 range, NearList *list, s32 wantType, s32 wantId) {
    Ent *other;
    Node *node;
    if (target == 0) {
        return;
    }
    range       = HalfSq(range);
    list->head  = 0xff;
    list->count = 0;
    for (node = CListManager_GetHead(&gActorLists[gScreen]); node != 0 && list->count < 0x20; node = node->next) {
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
        if (ok != 0 && (type != target->type || id != target->id) && (wantType == -1 || wantType == type) &&
            (wantId == -1 || wantId == id)) {
            Vec3 d      = other->Pos() - target->Pos();
            Fx32 distSq = Vec3_LengthSqShifted(&d, 1);
            if (distSq < range) {
                u8 prev = 0xff;
                u8 cur  = list->head;
                if (cur != 0xff) {
                    Fx32 dist;
                    dist = list->e[cur].dist;
                    while (dist < distSq) {
                        prev = cur;
                        cur  = list->e[cur].next;
                        if (cur == 0xff) {
                            break;
                        }
                        dist = list->e[cur].dist;
                    }
                }
                list->e[list->count].dist = distSq;
                list->e[list->count].ent  = other;
                if (prev == 0xff) {
                    list->e[list->count].next = list->head;
                    list->head                = list->count;
                } else {
                    list->e[prev].next        = list->count;
                    list->e[list->count].next = cur;
                }
                list->count++;
            }
        }
    }
}
}
