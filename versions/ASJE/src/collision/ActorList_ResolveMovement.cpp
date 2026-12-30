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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
    Vec3 &operator+=(const Vec3 &b) {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
    bool NonZero() const {
        return x != Fx32(0) || y != Fx32(0) || z != Fx32(0);
    }
};

struct Node {
    u8 pad0[4];
    Vec3 pos;
};

struct Obj {
    u8 pad0[0xa];
    u16 id;
    u16 type;
    u8 pad1[2];
    Vec3 vel;
    u8 pad2[0x24 - 0x1c];
    u8 f24[0x78 - 0x24];
    Vec3 pos;
    u8 pad3[0xdc - 0x84];
    u8 dirty;
    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

extern "C" {
extern s32 gScreen;
extern u8 data_0213913c[];
extern void *gWorld;
void World_MoveActor(void *, Obj *);
Node *CObjBgCollision_GetMainShape(void *);

/* Resolves collisions of the given moving actors against the scenery (characters and objects 0x11A SCart, 0x105
 * TumbleWeed), then adds their velocity (+0x10). */
void ActorList_ResolveMovement(u32 actorCount, Obj **actors) {
    u32 i;

    data_0213913c[gScreen] = 1;
    for (i = 0; i < actorCount; i++) {
        Obj *actor = actors[i];
        if (actor->type == 1 || actor->type == 2 || (actor->type == 0xb && actor->id == 0x11a) ||
            (actor->type == 0xb && actor->id == 0x105)) {
            World_MoveActor(gWorld, actor);
        }
        if (actor->vel.NonZero()) {
            Vec3 newPos = actor->GetPos() + actor->vel;
            actor->SetPos(newPos);
            Node *mainShape = CObjBgCollision_GetMainShape(actor->f24);
            if (mainShape != 0) {
                mainShape->pos += actor->vel;
            }
            actor->vel = Vec3(0, 0, 0);
        }
    }
    data_0213913c[gScreen] = 0;
}
}
