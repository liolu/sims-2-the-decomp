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
    Fx32 operator-() const {
        return Fx32(-v);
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
};

struct Obj {
    Vec3 pos;
    u8 pad[0xc];
    Fx32 r;
};

struct Node {
    Obj *data;
    Node *next;
    Obj *Data() const {
        return data;
    }
};

static inline Fx32 Abs(const Fx32 &x) {
    if (x < Fx32(0)) {
        return -x;
    }
    return x;
}

extern "C" {
Node *CListManager_GetHead(void *);
Fx32 Vec3_LengthSq(const Vec3 &);

/* Returns the first room light whose radius reaches position point; nextNode keeps the rest of the search. */
Obj *Light_FindInRange(void *lightList, Node *cursor, const Vec3 *point, Node **nextNode) {
    Node *n;
    Vec3 d(Fx32(0), Fx32(0), Fx32(0));
    if (cursor == 0) {
        cursor = CListManager_GetHead(lightList);
    }
    if (cursor == 0) {
        *nextNode = 0;
        return 0;
    }
    while (n != 0) {
        Obj *o = cursor->Data();
        cursor = cursor->next;
        n      = cursor;
        Fx32 r = o->r;
        d.x    = Abs(o->pos.x - point->x);
        d.y    = Abs(o->pos.y - point->y);
        d.z    = Abs(o->pos.z - point->z);
        if (Vec3_LengthSq(d) < r * r) {
            *nextNode = cursor;
            return o;
        }
    }
    *nextNode = 0;
    return 0;
}
}
