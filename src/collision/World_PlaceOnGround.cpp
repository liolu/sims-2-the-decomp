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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
    void SetFx(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    void Set(s32 ax, s32 ay, s32 az) {
        SetFx(Fx32(ax), Fx32(ay), Fx32(az));
    }
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    Vec3 &operator+=(const Vec3 &b) {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Box {
    Fx32 v[6];
};

struct Body {
    virtual void f0();
    virtual void f1();
    virtual void GetBox(Box *out);
    Vec3 pos;
};

struct Ent {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    u8 pad4[0x10 - 4];
    Vec3 vel;
    u8 pad1c[0x24 - 0x1c];
    u8 f24[0x78 - 0x24];
    Vec3 pos;
    u8 pad84[0xdc - 0x84];
    u8 dirty;

    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPosDirect(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
    void SetPosY(Fx32 y) {
        Vec3 p(pos.x, y, pos.z);
        SetPos(p);
    }
};

struct Col {
    u8 pad[0x38];
    void *mesh;
};

struct World {
    u8 pad[0xfc];
    Col *col;
};

extern "C" {
Body *CObjBgCollision_GetMainShape(void *);
void Box_Translate(const Box *b, const Vec3 &v, Box *out);
void Box_FromCenter(Box *out, const Vec3 *c, const Vec3 *h);
Fx32 Collision_GetGroundOffset(void *o, const Box *b, void *mesh, Fx32 k, Fx32 range = Fx32(0x32000));
void World_MoveActor(World *, Ent *);
}

static inline Vec3 Id(const Vec3 &v) {
    return v;
}

static inline void MakeBox(Box *b, const Vec3 &c, const Vec3 &h) {
    Box_FromCenter(b, &c, &h);
}

static inline void MoveY(Ent *e, const Fx32 &y) {
    e->SetPosY(y);
}

static inline void MoveDirect(Ent *e, const Vec3 &p) {
    e->SetPosDirect(p);
}

/* Puts actor actor on the room floor and pushes it out of walls in three passes. */
extern "C" void World_PlaceOnGround(World *world, Ent *actor) {
    if (world->col == 0 || world->col->mesh == 0) {
        return;
    }
    Body *b = CObjBgCollision_GetMainShape(actor->f24);
    if (b != 0) {
        Box box;
        actor->f5();
        b->GetBox(&box);
        Box_Translate(&box, b->pos, &box);
        Fx32 heightOffset = Collision_GetGroundOffset(0, &box, world->col->mesh, Fx32(0xb33));
        MoveY(actor, Fx32(actor->pos.y.v + heightOffset.v));
        b->pos.y.v += heightOffset.v;
        actor->vel = Vec3(0, 0, 0);
        for (s32 i = 0; i < 3; i++) {
            World_MoveActor(world, actor);
            MoveDirect(actor, actor->GetPos() + actor->vel);
            b->pos += actor->vel;
            actor->vel.Set(0, 0, 0);
        }
    } else {
        Box box;
        const Vec3 &ep = actor->pos;
        Vec3 c         = Id(ep);
        c.y += Fx32(0x2000);
        MakeBox(&box, c, Vec3(0x2000, 0x2000, 0x2000));
        Fx32 heightOffset = Collision_GetGroundOffset(0, &box, world->col->mesh, Fx32(0xb33));
        MoveY(actor, Fx32(actor->pos.y.v + heightOffset.v));
    }
}
