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
    Fx32 &operator+=(const Fx32 &b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(const Fx32 &b) {
        v -= b.v;
        return *this;
    }
    void Add(Fx32 b) {
        v += b.v;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = *this * b;
        return *this;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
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
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Rot {
    Fx32 x, y, z;
    Rot() {}
    Rot(const Rot &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    void Copy(const Rot &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Rot &operator=(const Rot &b) {
        Copy(b);
        return *this;
    }
    bool operator==(const Rot &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
    bool operator!=(const Rot &b) const {
        return !(*this == b);
    }
};

struct Mtx44;

struct Box {
    Fx32 v[6];
};

struct Tri;

struct Hit {
    Tri *tri;
    s32 f4;
    Fx32 dist;
    bool Ok() const {
        return dist < Fx32(0x2000);
    }
};

struct Col {
    u8 pad[0x38];
    void *mesh;
};

struct Ent;

struct World {
    u8 pad[0xf8];
    Ent *player;
    Col *col;
};

struct Game {
    u8 pad[0x2158];
    u8 f2158;
};

struct Pad {
    u16 trig;
    u16 held;
};

struct Script {
    u8 pad[0xdf0];
    s32 mode;
};

extern "C" {
extern World *gWorld;
extern Game *gState;
extern Pad *gPad;
extern Script *gGame;
extern Fx32 gFxZero;
extern Vec3 gVec3Zero;
extern Fx32 gAngle5Deg;
extern Fx32 gAngleZero;
extern Fx32 gAngle360Deg;
void MTX_Identity44_(Mtx44 *);
void MTX_ScaleApply44(Mtx44 *, Mtx44 *, s32, s32, s32);
void Mtx_SetRotation(Mtx44 *, Rot *);
Vec3 Mtx_TransformPoint44(Mtx44 *, const Vec3 &);
void Vec3_RotateY(Vec3 *v, const Fx32 &a);
Ent *World_FindNearestActor(World *, Ent *, s32, s32, Fx32, s32, s32);
s32 CObjBgCollision_GetMainShape(void *);
void Box_FromCenter(Box *out, const Vec3 *c, const Vec3 *h);
void Collision_SweepBox(void *mesh, Box *b, const Vec3 *dir, Hit *hit);
void World_CheckTriggerZones(World *, Ent *);
}

struct Mtx44 {
    s32 m[4][4];
    void Identity() {
        MTX_Identity44_(this);
    }
    void Scale(const Vec3 &s) {
        MTX_ScaleApply44(this, this, s.x.v, s.y.v, s.z.v);
    }
    void Rotate(Rot *r) {
        Mtx_SetRotation(this, r);
    }
    void SetTrans(const Vec3 &p) {
        m[3][0] = p.x.v;
        m[3][1] = p.y.v;
        m[3][2] = p.z.v;
    }
};

struct Ent {
    u8 pad0[0xa];
    u16 id;
    u8 padc[4];
    Vec3 vel;
    void *f1c;
    u8 pad20[4];
    u8 f24[0x78 - 0x24];
    Vec3 pos;
    Rot rot;
    Vec3 scale;
    Mtx44 mtx;
    u8 dirty;

    const Vec3 &GetPos() const {
        return pos;
    }
    const Rot &GetRot() const {
        return rot;
    }
    const Vec3 &GetScale() const {
        return scale;
    }
    Mtx44 *GetMtx() {
        if (dirty == 1) {
            dirty = 0;
            mtx.Identity();
            mtx.Scale(GetScale());
            mtx.Rotate(&rot);
            mtx.SetTrans(GetPos());
        }
        return &mtx;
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
    void SetRot(const Rot &r) {
        if (r != rot) {
            rot   = r;
            dirty = 1;
        }
    }
};

static inline Vec3 Id(const Vec3 &v) {
    return v;
}

static inline void MakeBox(Box *b, const Vec3 &c, const Vec3 &h) {
    Box_FromCenter(b, &c, &h);
}

static inline void MoveDirect(Ent *e, const Vec3 &p) {
    e->SetPosDirect(p);
}

static inline void Move(Ent *e, const Vec3 &p) {
    e->SetPos(p);
}

static inline Fx32 Wrap(Fx32 a) {
    while (a.v < gAngleZero.v) {
        a.v += gAngle360Deg.v;
    }
    while (a.v > gAngle360Deg.v) {
        a.v -= gAngle360Deg.v;
    }
    return a;
}

/* Reads the d-pad: up walks forward (3 times faster when `run` is set and the game allows it), down walks backward,
   left and right turn. For actors with `f1c` it first tries a spot 4 units ahead: an entity of type 11 or 2 or a wall
   there blocks walking forward and turning. Returns 1 when the actor moved or turned. */

/* Moves mover tank style: Up/Down move forward or back, Left/Right turn, blocked by walls, objects and NPCs; speed
 * 0x6A0, tripled when running. Returns 1 if it moves. */
extern "C" s32 Player_MoveTankStyle(Ent *mover, s32 run) {
    s32 moved   = 0;
    Vec3 pos0   = Id(mover->GetPos());
    Rot rot0    = mover->GetRot();
    s32 blocked = moved;
    if (mover->f1c != NULL) {
        Vec3 fwd(0, 0, 0x4000);
        Vec3_RotateY(&fwd, rot0.y);
        Vec3 probePos = Id(mover->GetPos());
        MoveDirect(mover, probePos + fwd);
        Ent *obstacle = World_FindNearestActor(gWorld, mover, 0xb, -1, Fx32(0x19000), -1, 1);
        if (obstacle != NULL && CObjBgCollision_GetMainShape(obstacle->f24) != 0) {
            blocked = 1;
        }
        if (blocked == 0) {
            obstacle = World_FindNearestActor(gWorld, mover, 2, -1, Fx32(0x19000), -1, 1);
            if (obstacle != NULL && obstacle->id != 0x37) {
                blocked = 1;
            }
        }
        if (blocked == 0) {
            Vec3 cur = Id(mover->GetPos());
            Vec3 dir(0, 0, 0);
            Vec3 boxCenter = Id(probePos);
            Box box;
            Hit hit;
            boxCenter.y.Add(Fx32(0x2000));
            dir = cur - probePos;
            MakeBox(&box, boxCenter, Vec3(0x1000, 0x1000, 0x1000));
            Collision_SweepBox(gWorld->col->mesh, &box, &dir, &hit);
            if (hit.Ok()) {
                blocked = 1;
            }
        }
        Move(mover, probePos);
    }
    Fx32 speed(0x6a0);
    if (gState->f2158 != 0 && run != 0) {
        speed *= Fx32(0x3000);
    }
    if ((gPad->held & 0x40) && blocked == 0) {
        moved         = 1;
        const Vec3 &p = mover->GetPos();
        Mtx44 *m      = mover->GetMtx();
        mover->vel    = Mtx_TransformPoint44(m, Vec3(gFxZero, gFxZero, speed)) - p;
    } else if (gPad->held & 0x80) {
        moved         = 1;
        const Vec3 &p = mover->GetPos();
        Mtx44 *m      = mover->GetMtx();
        mover->vel    = Mtx_TransformPoint44(m, Vec3(gFxZero, gFxZero, -speed)) - p;
    } else {
        mover->vel = gVec3Zero;
    }
    if ((gPad->held & 0x20) && blocked == 0) {
        moved = 1;
        rot0.y += gAngle5Deg;
    } else if ((gPad->held & 0x10) && blocked == 0) {
        moved = 1;
        rot0.y -= gAngle5Deg;
    }
    rot0.y = Wrap(rot0.y);
    Move(mover, pos0);
    mover->SetRot(rot0);
    if (gGame->mode == 0x32) {
        World_CheckTriggerZones(gWorld, mover);
    }
    return moved;
}
