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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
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

struct Ent {
    u8 pad0[0xa];
    u16 id;
    u16 type;
    u8 pade[0x78 - 0xe];
    Vec3 pos;
    Vec3 rot;
    u8 pad90[0xdc - 0x90];
    u8 dirty;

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
};

struct World {
    u8 pad[0xf8];
    Ent *player;
    Col *col;
    Ent *GetPlayer() const {
        return player;
    }
};

struct Msg {
    u8 raw[0x10];
};

extern "C" {
extern s32 gScreen;
extern World *gWorld;
extern s32 gGame;
void Vec3_RotateY(Vec3 *v, const Fx32 &a);
Ent *World_FindNearestActor(World *, Ent *, s32, s32, Fx32, s32, s32);
void Box_FromCenter(Box *out, const Vec3 *c, const Vec3 *h);
void Collision_SweepBox(void *mesh, Box *b, const Vec3 *dir, Hit *hit);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
void CVacuumControllerParams_Ctor(Msg *);
s32 Sound_Play(s32);
void Actor_PushController(Ent *, s32, Msg *, void *);
void ControllerParams_Dtor(Msg *);
}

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

/* Switches the current engine (0 or 1). */
static inline void Flip() {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

/* Moves the player 5 units forward to look for entities of type 11 (other than id 0x100) or 2 nearby and for a wall on
   the way, puts the player back, and starts the action (message 0x13) with a sound only when nothing is there. */

/* Uses the vacuum: checks the free space 5 units in front of the player, then opens menu 0x24 and controller 0x13;
 * otherwise plays the refusal sound 0x160. */
extern "C" void CToolVacuum_Use(void) {
    Flip();
    s32 blocked = 0;
    Vec3 rot    = gWorld->GetPlayer()->rot;
    Vec3 fwd(0, 0, 0x5000);
    Vec3_RotateY(&fwd, rot.y);
    Vec3 pos = Id(gWorld->GetPlayer()->pos);
    MoveDirect(gWorld->GetPlayer(), pos + fwd);
    Ent *near = World_FindNearestActor(gWorld, gWorld->GetPlayer(), 0xb, -1, Fx32(0x19000), -1, 1);
    if (near != 0 && (near->type != 0xb || near->id != 0x100)) {
        blocked = 1;
    }
    if (blocked == 0) {
        if (World_FindNearestActor(gWorld, gWorld->GetPlayer(), 2, -1, Fx32(0x19000), -1, 1) != 0) {
            blocked = 1;
        }
    }
    if (blocked == 0) {
        Vec3 cur = Id(gWorld->GetPlayer()->pos);
        Vec3 dir(0, 0, 0);
        Vec3 c = Id(pos);
        Box box;
        Hit hit;
        c.y += Fx32(0x2000);
        dir = cur - pos;
        MakeBox(&box, c, Vec3(0x1000, 0x1000, 0x1000));
        Collision_SweepBox(gWorld->col->mesh, &box, &dir, &hit);
        if (hit.Ok()) {
            blocked = 1;
        }
    }
    Move(gWorld->GetPlayer(), pos);
    Flip();
    if (blocked == 0) {
        Sound_Play(0x159);
        Game_OpenMenu(gGame, 0x24, 1, 0, 0, 0);
        Flip();
        Msg msg;
        CVacuumControllerParams_Ctor(&msg);
        Actor_PushController(gWorld->GetPlayer(), 0x13, &msg, 0);
        Flip();
        ControllerParams_Dtor(&msg);
    } else {
        Sound_Play(0x160);
    }
}
