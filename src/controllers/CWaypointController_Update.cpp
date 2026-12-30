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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(const Vec3 &b) {
        Copy(b);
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

struct Link {
    virtual ~Link();
};

struct Ent {
    u8 pad0[0xc];
    u16 kind;
    u8 pade[2];
    Vec3 vel;
    u8 pad1c[8];
    u8 f24[0x78 - 0x24];
    Vec3 pos;
    u8 pad84[0xdc - 0x84];
    u8 dirty;
    u8 paddd[3];
    u8 queue[0x130 - 0xe0];
    Link *f130;
    Ent *f134;
    u8 pad138[0x1f8 - 0x138];
    u16 f1f8 : 1;
    u8 pad1fa[4];
    u16 anim;
    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
};

struct Spot {
    s32 f0;
    Vec3 pos;
};

struct Graph {
    void *n[32];
    u8 count;
};

struct World {
    u8 pad0[0x6c];
    Graph graph;
    u8 padf0[0xfc - 0x6c - 0x84];
    void *room;
};

/* built by CFadeControllerParams_Ctor */
struct Msg46 {
    u8 base[0x10];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 f23;
};

/* built by CMoveToControllerParams_Ctor */
struct WalkEvt {
    u8 base[0x10];
    Vec3 pos;
    Fx32 f1c;
    Fx32 f20;
    u8 pad24[2];
    u8 f26;
    u8 f27;
    u16 anim;
    u8 f2a;
};

/* built by CRunScriptControllerParams_Ctor */
struct Msg30 {
    u8 base[0x10];
    u8 f10;
    u8 f11;
    u8 pad12[2];
};

/* built by CRebootAIControllerParams_Ctor */
struct Msg49 {
    u8 base[0x10];
};

/* built by CAnimationControllerParams_Ctor */
struct AnimEvt {
    u8 base[0x10];
    u8 pad10[0x20];
    u16 anim;
    u8 pad32[0xa];
};

struct Act {
    void *vt;
    u8 pad4[0x13 - 4];
    u8 done;
    u8 pad14[0x28 - 0x14];
    Vec3 target;
    Ent *goal;
    Ent *ent;
    Fx32 radius;
    s32 f40;
    u16 anim;
    u8 f46;
    u8 f47;
    u8 f48;
    u8 f49;
    u8 f4a;
    u8 f4b;
    Vec3 next;
    Fx32 speed;
    s8 f5c;
    u8 pad5d[3];
    s8 *path;
    u8 idx;
    u8 f65;
    u8 pad66[2];
    s32 f68;
    Vec3 last;
    Vec3 far;
    s32 timer;
};

extern "C" {
extern World *gWorld;
Spot *CObjBgCollision_FindShape(void *, s32, s32);
Fx32 Vec3_LengthSq(const Vec3 &);
void Actor_PlayAnim(Ent *, s32, s32, s32, s32);
s8 *Waypoint_FindPath(Graph *, const Vec3 *, const Vec3 *);
void Waypoint_GetPosition(Graph *, u8, Vec3 *);
Fx32 Waypoint_GetRadius(Graph *, u8);
void World_PlaceOnGround(World *, Ent *);
void CScene_RunScript(void *, u8);
void CWaypointController_Steer(Act *);
s32 CControllerManager_HasController(void *, s32, s32);
void CControllerManager_KillByType(void *, s32, s32);
void CFadeControllerParams_Ctor(Msg46 *);
void CMoveToControllerParams_Ctor(WalkEvt *);
void CRunScriptControllerParams_Ctor(Msg30 *);
void CRebootAIControllerParams_Ctor(Msg49 *);
void CAnimationControllerParams_Ctor(AnimEvt *);
void Actor_PushController(Ent *, s32, void *, void *);
void Actor_AddController(Ent *, s32, void *, void *);
void CRunScriptControllerParams_Dtor(Msg30 *);
void CMoveToControllerParams_Dtor(WalkEvt *);
void CFadeControllerParams_Dtor(Msg46 *);
void CAnimationControllerParams_Dtor(AnimEvt *);
void CRebootAIControllerParams_Dtor(Msg49 *);
}

static inline void Move(Ent *e, const Vec3 &p) {
    e->SetPos(p);
}

static inline void Destroy(Link *p) {
    delete p;
}

/* stuck: puts the actor on the target through the event queue */
static inline void Warp(Act *o) {
    Msg46 hide;
    CFadeControllerParams_Ctor(&hide);
    WalkEvt walk;
    CMoveToControllerParams_Ctor(&walk);
    if (o->f48 != 0) {
        Msg30 m;
        CRunScriptControllerParams_Ctor(&m);
        m.f11 = o->f48;
        Actor_PushController(o->ent, 0x30, &m, 0);
        CRunScriptControllerParams_Dtor(&m);
    }
    hide.f20 = 1;
    hide.f1c = 0x18;
    Actor_PushController(o->ent, 0x46, &hide, 0);
    walk.f2a = 1;
    walk.pos.Copy(o->target);
    Actor_PushController(o->ent, 6, &walk, 0);
    hide.f20 = 0;
    Actor_PushController(o->ent, 0x46, &hide, 0);
    Actor_PlayAnim(o->ent, 0, 1, 1, 0);
    o->done = 1;
    CMoveToControllerParams_Dtor(&walk);
    CFadeControllerParams_Dtor(&hide);
}

/* stuck, for an actor of kind 2 without action 0x18 queued: drops action 5 and what the actor holds */
static inline void Drop(Act *o) {
    CControllerManager_KillByType(o->ent->queue, 5, 1);
    if (o->ent->f130 != 0) {
        Destroy(o->ent->f130);
        o->ent->f130 = 0;
    }
    if (o->ent->f134 != 0) {
        o->ent->f134->f134 = 0;
        o->ent->f134       = 0;
    }
    Msg49 m;
    CRebootAIControllerParams_Ctor(&m);
    AnimEvt anim;
    CAnimationControllerParams_Ctor(&anim);
    Actor_AddController(o->ent, 0x49, &m, 0);
    anim.anim = 0x128;
    Actor_PushController(o->ent, 3, &anim, 0);
    CAnimationControllerParams_Dtor(&anim);
    CRebootAIControllerParams_Dtor(&m);
}

/* Update of the walk-to action: follows the goal along the path, ends when it is in range, and every 64 / 384 frames
   checks whether the actor is stuck. */

/* Follows the computed path to the target, runs script +0x48 on arrival and, if the actor is stuck, teleports it
 * with a fade or restarts its behaviour. */
extern "C" void CWaypointController_Update(Act *self) {
    if (self->goal != 0) {
        if (self->f47 == 0) {
            self->target.Copy(self->goal->GetPos());
        } else {
            Spot *s = CObjBgCollision_FindShape(self->goal->f24, 2, 0x7fffffff);
            self->target.Copy(s->pos);
        }
    }
    Vec3 toTarget = self->target - self->ent->GetPos();
    if (self->anim != self->ent->anim || self->ent->f1f8 == 1) {
        if (Vec3_LengthSq(toTarget) > self->radius * self->radius) {
            Actor_PlayAnim(self->ent, self->anim, 1, 1, 0);
        }
    }
    if (self->path == 0 && self->f65 != 0) {
        self->path = Waypoint_FindPath(&gWorld->graph, &self->target, &self->ent->GetPos());
        self->idx  = 0;
    }
    if (self->path != 0) {
        if (self->path[self->idx] != -1) {
            Waypoint_GetPosition(&gWorld->graph, self->path[self->idx], &self->next);
            if (Vec3_LengthSq(self->ent->GetPos() - self->next) <=
                Waypoint_GetRadius(&gWorld->graph, self->path[self->idx]) *
                    Waypoint_GetRadius(&gWorld->graph, self->path[self->idx])) {
                self->idx++;
            }
        } else {
            self->next.Copy(self->target);
        }
    } else {
        self->f65 = 0;
        self->next.Copy(self->target);
    }
    Vec3 remaining = self->target - self->ent->GetPos();
    if (Vec3_LengthSq(remaining) <= self->radius * self->radius) {
        self->ent->vel = Vec3(0, 0, 0);
        if (self->f46 != 0) {
            Vec3 p(self->target);
            p.y += Fx32(0x4000);
            Move(self->ent, p);
            World_PlaceOnGround(gWorld, self->ent);
        }
        self->done = 1;
        if (self->f48 == 0) {
            return;
        }
        CScene_RunScript(gWorld->room, self->f48);
        return;
    }
    CWaypointController_Steer(self);
    if (self->f4a == 0) {
        return;
    }
    if ((self->timer & 0x3f) == 0) {
        self->last.Copy(self->ent->GetPos());
    }
    if (self->timer == 0) {
        self->far.Copy(self->ent->GetPos());
    }
    s32 stuck = 0;
    self->timer++;
    if (self->timer == 0x180) {
        self->timer = 0;
        if (Vec3_LengthSq(Vec3(self->ent->GetPos() - self->last)) <= Fx32(0x4000)) {
            stuck = 1;
        }
    }
    if ((self->timer & 0x3f) == 0) {
        if (Vec3_LengthSq(Vec3(self->ent->GetPos() - self->far)) <= Fx32(0x64000)) {
            stuck = 1;
        }
    }
    if (stuck == 0) {
        return;
    }
    if (self->ent->kind != 2 || CControllerManager_HasController(self->ent->queue, 0x18, 0) != 0) {
        Warp(self);
    } else {
        Drop(self);
    }
}
