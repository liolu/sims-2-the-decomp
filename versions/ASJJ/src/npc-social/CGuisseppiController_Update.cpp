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
    bool operator<=(Fx32 b) const {
        return v <= b.v;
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
        x = b.x;
        y = b.y;
        z = b.z;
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

struct Queue {
    u8 pad0[8];
    s32 count;
    s32 pos;
    void Clear() {
        count = 0;
        pos   = 0;
    }
};

enum ActorId {
    ACTOR_ID_0   = 0,
    ACTOR_ID_END = 0x14b
};

enum Place {
    PLACE_0  = 0,
    PLACE_1E = 0x1e
};

struct Actor {
    void *vt;
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x78 - 0xc];
    Vec3 pos;
    u8 pad84[0xdc - 0x84];
    u8 dirty;
    u8 paddd[3];
    u8 fe0[0x128 - 0xe0];
    u8 f128[8];
    Queue *queue;
    Actor *partner;
    u8 pad138[0x214 - 0x138];
    u8 f214[4];
    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    ActorId GetId() const {
        return (ActorId) id;
    }
};

static inline void Move(Actor *a, const Vec3 &p) {
    a->SetPos(p);
}

struct Obj {
    void *vt;
    Actor *owner;
    u8 pad8[0x34 - 8];
    u8 f34;
    u8 pad35[3];
    s32 f38;
    s32 f3c;
    u8 pad40[4];
    Actor *target;
    Actor *f48;
    s16 id;
};

enum Career {
    CAREER_0   = 0,
    CAREER_MAX = 0x7fffffff
};

struct Sim {
    s32 f0;
    s32 f4;
    s32 goal;
    s32 fc;
    s32 state;
    u8 pad14[6];
    u8 job;
    u8 pad1b[0x2c - 0x1b];
    Career GetJob() const {
        return (Career) job;
    }
};

struct Info {
    s32 id;
    s32 type;
    s8 kind;
};

struct Party {
    u8 pad[4];
};

struct Homes {
    u8 owner[0x2a];
    u8 Get(Place i) const {
        const u8 *p = owner;
        p += i;
        return *p;
    }
};

struct Game {
    u32 flags;
    u8 pad4[0x21e4 - 4];
    Sim sims[13];
    u8 pad2418[0x2444 - 0x2420];
    Actor *f243c;
    u8 pad2440[0x2fac - 0x2448];
    u8 f2fa4[0x4200 - 0x2fac];
    u8 party[0x44a4 - 0x4200];
    Homes homes;
    Sim *GetSim(ActorId i) {
        Sim *p = sims;
        p += i;
        return p;
    }
};

struct Mode {
    u8 pad0[4];
    s32 state;
};

struct Sys {
    u8 pad0[0xdac];
    Mode *mode;
};

struct World {
    u8 pad0[0xf4];
    s32 level;
    Actor *player;
    Place GetPlace() const {
        return (Place) level;
    }
};

struct Spot {
    Vec3 pos;
    u8 padc[0x19 - 0xc];
    u8 dir;
};

struct Msg03 {
    u8 base[0x10];
    s32 sound;
    u8 pad14[0x30 - 0x14];
    u16 kind;
    u8 pad32[0xa];
};

struct Msg08 {
    u8 base[0x10];
    u8 pad10[0x1c - 0x10];
    u16 time;
    u8 pad1e[0x30 - 0x1e];
    u16 f30;
    u16 f32;
    u8 pad34[0x40 - 0x34];
    s32 sound;
    u8 pad44[4];
};

struct Msg0a {
    u8 base[0x28];
};

struct Msg10 {
    u8 base[0x10];
    u8 pad10[0x28 - 0x10];
    Actor *target;
    u8 pad2c[4];
};

struct Msg1b {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[8];
    Fx32 speed;
    u8 pad28[0xc];
};

struct Msg21 {
    u8 base[0x10];
    Actor *who;
    u16 kind;
    u8 pad16[2];
    Actor *arg;
};

struct Flag302 {
    u8 flags;
    u8 pad[0x302 - 1];
};

extern "C" {
extern World *gWorld;
extern Game *gState;
extern Sys *gGame;
extern u32 data_0211d27c[];
extern u32 data_0211d2dc[];
extern Info gGuisseppiObjectActions[];
extern Flag302 data_0213e538[];

s32 CControllerManager_HasController(void *, s32, s32);
void CControllerManager_KillChildren(void *, Obj *);
Fx32 Vec3_LengthSq(const Vec3 &);
s32 Hotel_IsStatueOfferingActive(void *);
s32 State_GetFlag(Game *, s32);
void GPMenu_CCore_RefreshTarget(Mode *, Actor *);
void IInteractable_RestoreActions(Queue *);
void CWaitForControllerParams_Ctor(Msg08 *);
void CGradualLookAtControllerParams_Ctor(Msg10 *);
void CRandomWalkControllerParams_Ctor(Msg0a *);
void CAnimationControllerParams_Ctor(Msg03 *);
void CMessageControllerParams_Ctor(Msg21 *);
void CWaypointControllerParams_Ctor(Msg1b *);
void ControllerParams_Dtor(void *);
void Actor_PushController(Actor *, s32, void *, Obj *);
void Actor_AddController(Actor *, s32, void *, Obj *);
s32 Npc_GetVoiceSound(Sim *, s32);
Actor *World_FindNearestActor(World *, Actor *, s32, s32, Fx32, s32, s32);
s32 Npc_HasQuest(Sim *, s32, s32);
s32 Random_GetRange(s32, s32);
s32 World_GetZoneCount(World *, s32);
Spot *World_GetZone(World *, s32, u8);
void Zone_GetRandomPoint(Spot *, Vec3 *);
s32 Hotel_IsRoomBuilt(void *, s32);
s32 Room_IsPublic(Sim *, s32);
void CControllerManager_SendMessage(void *, s32, Vec3 *, s32);
s32 Random_Chance(s32);
void Actor_FaceActor(Actor *, Actor *, s32);
s32 Npc_GetActionRequest(void *, s32, s32, s32);
s32 Npc_GetConversation(void *, s32);
void Bubble_Show(void *, Actor *, s32, u16, s32);
Actor *World_PickRandomActor(World *, Actor *, s32, s32);
Actor *World_FindActor(World *, s32, s32);
s32 CActor_GetBasicAnim(Actor *, s32);
void Actor_PlayAnim(Actor *, s32, s32, s32, s32);
}

static inline bool IsAway(Obj *o) {
    u32 v = gState->homes.Get(gWorld->GetPlace());
    return v < 0x2a && v != data_0211d27c[o->owner->id];
}

static inline s32 GetMode() {
    Mode *m = gGame->mode;
    return m ? m->state : 0x32;
}

static inline bool IsUnlocked(s32 i) {
    return data_0213e538[i].flags & 1;
}

static inline bool IsFree(u32 id) {
    bool ok = true;
    if (id >= 0x11 && id <= 0x16) {
        if (!IsUnlocked(id - 0x11)) {
            ok = false;
        }
    }
    return ok;
}

static inline bool HasInfo(s32 id) {
    bool found = false;
    for (u16 i = 0; gGuisseppiObjectActions[i].id != 0x14b; i++) {
        if (id == gGuisseppiObjectActions[i].id) {
            found = true;
            break;
        }
    }
    return found;
}

/* NPC brain: fright at the rat costume or the ghost, leaving through a door, greeting the player, visiting a
 * random object or wandering. */
extern "C" void CGuisseppiController_Update(Obj *self) {
    if (CControllerManager_HasController(self->owner->fe0, 0x18, 0)) {
        return;
    }
    if (self->f38 > 0 && self->f34 == 0) {
        self->f38--;
    }
    if (self->id == 0x69) {
        u32 v = gState->homes.Get(gWorld->GetPlace());
        if (v < 0x2a && v != data_0211d27c[self->owner->id]) {
            self->id = -1;
        }
    }
    if (Hotel_IsStatueOfferingActive(gState->party) == 0 && State_GetFlag(gState, 0x26) != 0) {
        Actor *t = gState->f243c;
        if (t != 0) {
            self->owner->queue->Clear();
            Mode *m = gGame->mode;
            if ((m ? m->state : 0x32) == 0xc) {
                GPMenu_CCore_RefreshTarget(m, self->owner);
            }
            Msg08 waitParams;
            CWaitForControllerParams_Ctor(&waitParams);
            waitParams.f30  = 0x54;
            waitParams.time = 0;
            Actor_PushController(self->owner, 8, &waitParams, self);
            Msg10 lookParams;
            CGradualLookAtControllerParams_Ctor(&lookParams);
            lookParams.target = t;
            Actor_PushController(self->owner, 0x10, &lookParams, self);
            ControllerParams_Dtor(&lookParams);
            ControllerParams_Dtor(&waitParams);
            return;
        }
    }
    if (self->target != 0) {
        if (self->owner->partner != 0) {
            self->owner->queue->Clear();
            IInteractable_RestoreActions(self->owner->queue);
            Mode *m = gGame->mode;
            if ((m ? m->state : 0x32) == 0xc) {
                GPMenu_CCore_RefreshTarget(m, self->owner);
            }
            if (self->owner->partner == self->target) {
                self->target->partner = 0;
            }
            self->owner->partner = 0;
        }
        self->target = 0;
    }
    if (!CControllerManager_HasController(self->owner->fe0, 10, 0)) {
        Msg0a m;
        CRandomWalkControllerParams_Ctor(&m);
        Actor_AddController(self->owner, 10, &m, self);
        ControllerParams_Dtor(&m);
    }
    if (gState->flags & 0x20) {
        if (Vec3_LengthSq(gWorld->player->GetPos() - self->owner->GetPos()) < Fx32(0x64000)) {
            Msg03 animParams;
            CAnimationControllerParams_Ctor(&animParams);
            animParams.kind = 0x14;
            Actor_PushController(self->owner, 3, &animParams, self);
            animParams.kind = 0x13;
            Actor_PushController(self->owner, 3, &animParams, self);
            animParams.kind  = 0x12;
            animParams.sound = Npc_GetVoiceSound(&gState->sims[self->owner->id], 8);
            Actor_PushController(self->owner, 3, &animParams, self);
            ControllerParams_Dtor(&animParams);
            return;
        }
    }
    if (World_FindNearestActor(gWorld, self->owner, 2, 0x37, Fx32(0x384000), -1, 1) != 0 &&
        Npc_HasQuest(gState->sims, 0x863, -1) != 0) {
        Msg03 animParams;
        CAnimationControllerParams_Ctor(&animParams);
        animParams.kind = 0x14;
        Actor_PushController(self->owner, 3, &animParams, self);
        animParams.kind = 0x13;
        Actor_PushController(self->owner, 3, &animParams, self);
        animParams.kind  = 0x12;
        animParams.sound = Npc_GetVoiceSound(&gState->sims[self->owner->id], 8);
        Actor_PushController(self->owner, 3, &animParams, self);
        ControllerParams_Dtor(&animParams);
        return;
    }
    if ((u16) Random_GetRange(0, 1000) <= 5) {
        s32 npcState = gState->GetSim(self->owner->GetId())->state;
        if (npcState == 3 || npcState == 5 || npcState == 10) {
            s32 n = World_GetZoneCount(gWorld, 0);
            Vec3 v(0, 0, 0);
            if (n > 0) {
                Zone_GetRandomPoint(World_GetZone(gWorld, 0, Random_GetRange(0, (u8) (n - 1))), &v);
                if (gWorld->level != 0x14 && gWorld->level != 0x13) {
                    s32 cnt           = World_GetZoneCount(gWorld, 0x12);
                    Spot *nearestSpot = 0;
                    for (s32 i = 0; i < cnt; i++) {
                        Spot *s = World_GetZone(gWorld, 0x12, i);
                        if (nearestSpot == 0 || Vec3_LengthSq(s->pos - v) < Vec3_LengthSq(nearestSpot->pos - v)) {
                            nearestSpot = s;
                        }
                    }
                    if (Hotel_IsRoomBuilt(gState->party, nearestSpot->dir) != 0 &&
                        Room_IsPublic(gState->sims, nearestSpot->dir) != 0) {
                        Vec3 oldPos = self->owner->GetPos();
                        Move(self->owner, nearestSpot->pos);
                        Actor *t = World_FindNearestActor(gWorld, self->owner, 0xf, -1, Fx32(0x64000), -1, 0);
                        Move(self->owner, oldPos);
                        if (t != 0) {
                            self->f48 = t;
                        }
                        gState->sims[self->owner->id].goal = nearestSpot->dir;
                        CControllerManager_SendMessage(self->owner->f128, 0x1f, &v, 2);
                    }
                } else {
                    if (gWorld->level == 0x14) {
                        v                                  = Vec3(-0x1000, 0, 0x5d000);
                        gState->sims[self->owner->id].goal = 0xd;
                        if (Random_Chance(0x42) != 0) {
                            if (Random_Chance(0x32) != 0) {
                                gState->sims[self->owner->id].goal = 0x13;
                            } else {
                                gState->sims[self->owner->id].goal = 0x1b;
                            }
                        }
                    } else {
                        v = Vec3(0x1000, 0x5000, -0x76000);
                        if (Random_Chance(0x32) != 0) {
                            gState->sims[self->owner->id].goal = 0xd;
                        } else {
                            gState->sims[self->owner->id].goal = 0x1b;
                        }
                    }
                    CControllerManager_SendMessage(self->owner->f128, 0x1f, &v, 2);
                }
            }
        }
    }
    if ((u16) Random_GetRange(0, 1000) <= 500 && self->f3c == 0 && !(gState->flags & 0x20)) {
        Vec3 d = gWorld->player->GetPos() - self->owner->GetPos();
        if (Vec3_LengthSq(d) <= Fx32(0x9c4000)) {
            self->f3c = 500;
            Msg03 animParams;
            CAnimationControllerParams_Ctor(&animParams);
            Sim *s           = gState->GetSim(self->owner->GetId());
            animParams.sound = Npc_GetVoiceSound(s, s->job + 4);
            animParams.kind  = 0x4d;
            switch (gState->sims[self->owner->id].job) {
                case 0:
                    break;
                case 1:
                    animParams.kind = 0x10c;
                    break;
                case 2:
                    animParams.kind = 0xe8;
                    break;
                case 3:
                    animParams.kind = 0x120;
                    break;
                case 4:
                    animParams.kind = 0x12c;
                    break;
            }
            Actor_FaceActor(self->owner, gWorld->player, 0);
            Actor_PushController(self->owner, 3, &animParams, self);
            if (Npc_GetActionRequest(gState->f2fa4, self->owner->id, 0, 0) == 1 ||
                Npc_GetConversation(gState->f2fa4, self->owner->id) != 0xd8) {
                self->f3c = 100;
                Bubble_Show(self->owner->f214, self->owner, 4, 0, 0x3c);
            } else {
                Bubble_Show(self->owner->f214, self->owner, 0, gState->sims[self->owner->id].GetJob(), 0x3c);
            }
            ControllerParams_Dtor(&animParams);
            return;
        }
    }
    if (self->f3c > 0) {
        self->f3c--;
    }
    if (Random_Chance(0x5a) != 0) {
        u16 i;
        Actor *t = gWorld->player->partner;
        if (t != 0) {
            const u32 *objectIds = data_0211d2dc;
            for (i = 0; objectIds[i] != 0x14b; i++) {
                if (objectIds[i] == t->GetId()) {
                    self->target = t;
                    CControllerManager_KillChildren(self->owner->fe0, self);
                    Msg21 msgParams;
                    CMessageControllerParams_Ctor(&msgParams);
                    msgParams.arg  = self->target;
                    msgParams.kind = 0x58;
                    msgParams.who  = self->owner;
                    Actor_PushController(self->owner, 0x21, &msgParams, self);
                    Msg1b walkParams;
                    CWaypointControllerParams_Ctor(&walkParams);
                    walkParams.pos   = self->target->GetPos();
                    walkParams.speed = Fx32(0xc000);
                    Actor_PushController(self->owner, 0x1b, &walkParams, self);
                    ControllerParams_Dtor(&walkParams);
                    ControllerParams_Dtor(&msgParams);
                    return;
                }
            }
        }
    }
    s32 visiting = 0;
    u16 r        = Random_GetRange(0, 1000);
    if ((r <= 100 || IsAway(self)) && gWorld->level != 0x1e) {
        if (r <= 100) {
            self->target = World_PickRandomActor(gWorld, self->owner, 0xb, -1);
        } else {
            self->target = World_FindActor(gWorld, 0xb, 0x69);
        }
        if (self->target != 0 && self->target->partner == 0) {
            u32 id = self->target->id;
            if (self->id != (s32) id && IsFree(id) && HasInfo(id)) {
                CControllerManager_KillChildren(self->owner->fe0, self);
                Msg21 msgParams;
                CMessageControllerParams_Ctor(&msgParams);
                msgParams.arg  = self->target;
                msgParams.kind = 0x57;
                msgParams.who  = self->owner;
                Actor_PushController(self->owner, 0x21, &msgParams, self);
                Msg1b walkParams;
                CWaypointControllerParams_Ctor(&walkParams);
                walkParams.pos   = self->target->GetPos();
                walkParams.speed = Fx32(0xc000);
                Actor_PushController(self->owner, 0x1b, &walkParams, self);
                visiting = 1;
                ControllerParams_Dtor(&walkParams);
                ControllerParams_Dtor(&msgParams);
            }
        }
    }
    if (Random_Chance(0x46) != 0) {
        s32 n     = World_GetZoneCount(gWorld, 0xd);
        s32 level = gWorld->level;
        if (((level == 0x1a || level == 0x10) && GetMode() == 0x12) || (level != 0x1a && level != 0x10)) {
            Vec3 v(0, 0, 0);
            if (n > 0) {
                self->id = -1;
                Zone_GetRandomPoint(World_GetZone(gWorld, 0xd, Random_GetRange(0, (u8) (n - 1))), &v);
                Msg1b walkParams;
                CWaypointControllerParams_Ctor(&walkParams);
                walkParams.pos   = v;
                walkParams.speed = Fx32(0x5000);
                Msg03 animParams;
                CAnimationControllerParams_Ctor(&animParams);
                Msg08 waitParams;
                CWaitForControllerParams_Ctor(&waitParams);
                waitParams.time  = Random_GetRange(0x96, 0x12c);
                waitParams.f30   = 0xac;
                waitParams.f32   = 0xad;
                waitParams.sound = Npc_GetVoiceSound(&gState->sims[self->owner->id], 3);
                Actor_PushController(self->owner, 8, &waitParams, self);
                Actor_PushController(self->owner, 0x1b, &walkParams, self);
                Actor_PlayAnim(self->owner, CActor_GetBasicAnim(self->owner, 0), 0, 1, 0);
                ControllerParams_Dtor(&waitParams);
                ControllerParams_Dtor(&animParams);
                ControllerParams_Dtor(&walkParams);
                return;
            }
        }
    }
    if (visiting == 0) {
        self->target = 0;
    }
}
