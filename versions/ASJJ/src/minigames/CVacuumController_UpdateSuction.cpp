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
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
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
};

struct Mtx44;

extern "C" {
void MTX_Identity44_(Mtx44 *);
void MTX_ScaleApply44(Mtx44 *, Mtx44 *, s32, s32, s32);
void Mtx_SetRotation(Mtx44 *, Vec3 *);
Vec3 Mtx_TransformPoint44(Mtx44 *, const Vec3 &);
}

struct Mtx44 {
    s32 m[4][4];
    void Identity() {
        MTX_Identity44_(this);
    }
    void Scale(const Vec3 &s) {
        MTX_ScaleApply44(this, this, s.x.v, s.y.v, s.z.v);
    }
    void Rotate(Vec3 *r) {
        Mtx_SetRotation(this, r);
    }
    void SetTrans(const Vec3 &p) {
        m[3][0] = p.x.v;
        m[3][1] = p.y.v;
        m[3][2] = p.z.v;
    }
};

struct Ent {
    u8 pad0[0x78];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    Mtx44 mtx;
    u8 dirty;
    u8 paddd[3];
    u32 bits[4];
    u8 padf0[0x1f8 - 0xf0];
    u16 busy : 1;
    u16 rest : 15;
    u8 pad1fa[4];
    u16 action;

    const Vec3 &GetPos() const {
        return pos;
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
};

struct Icon {
    u8 f0;
    u8 on;
};

struct Self {
    void *vt;
    Ent *player;
    u8 pad8[0x28 - 8];
    Ent *target;
    u8 pad2c[4];
    Icon *icon;
};

struct Game {
    u8 pad0[0x18];
    u8 f18[0x21e4 - 0x18];
    u8 slots[0x4538 - 0x21e4];
    u8 f4530[4];
};

struct Keys {
    u16 f0;
    u16 held;
};

struct Msg1e {
    u8 base[0x18];
};

struct Msg47 {
    u8 base[0x34];
};

struct Msg46 {
    u8 base[0x24];
};

struct Msg3 {
    u8 base[0x10];
    s32 f10;
    u8 pad14[0x30 - 0x14];
    u16 f30;
    u8 pad32[0x3c - 0x32];
};

extern "C" {
extern void *gWorld;
extern Game *gState;
extern Keys *gPad;
extern Fx32 gFxZero;
s32 Player_MoveTankStyle(Ent *, s32);
Ent *World_FindNearestActor(void *, Ent *, s32, s32, Fx32, s32, s32);
s32 CControllerManager_HasController(void *, s32, s32);
Fx32 Vec3_LengthSq(const Vec3 &);
void Player_CountDustCleaned(void *);
void Dust_RemoveFromCurrentRoom(void *);
void CKillControllerParams_Ctor(void *);
void CScaleControllerParams_Ctor(void *);
void CFadeControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
s32 Actor_AddController(Ent *, s32, void *, s32);
s32 Actor_PushController(Ent *, s32, void *, s32);
void ControllerParams_Dtor(void *);
void Npc_CompleteQuestById(void *, s32, s32);
void Actor_PlayAnim(Ent *, s32, s32, s32, s32);
}

static inline Vec3 Id(const Vec3 &v) {
    return v;
}

/* Moves the player and sucks up the dust (object 0x100) or the ghost (NPC 0x37) within 3 units of the nozzle;
 * sucking up the ghost completes quest 0x863. */
extern "C" void CVacuumController_UpdateSuction(Self *self) {
    s32 moved = Player_MoveTankStyle(self->player, 0);
    Fx32 range;
    range.v      = 0x384000;
    self->target = World_FindNearestActor(gWorld, self->player, 0xb, 0x100, range, -1, 1);
    s32 found    = 0;
    range.v      = 0x384000;
    Ent *e       = World_FindNearestActor(gWorld, self->player, 2, 0x37, range, -1, 1);
    if (e != 0 && CControllerManager_HasController(e->bits, 0x1e, 0) == 0) {
        if (self->target != 0) {
            const Vec3 &a = Id(self->target->GetPos());
            const Vec3 &b = Id(e->GetPos());
            Vec3 p        = Id(self->player->GetPos());
            if (Vec3_LengthSq(a - p) >= Vec3_LengthSq(b - p)) {
                self->target = e;
                found        = 1;
            }
        } else {
            self->target = e;
            found        = 1;
        }
    }
    if (self->icon != 0) {
        self->icon->on = 0;
    }
    if (self->target != 0) {
        Ent *pl  = self->player;
        Vec3 pos = Id(pl->GetPos());
        Mtx44 *m = pl->GetMtx();
        pos      = Mtx_TransformPoint44(m, Vec3(gFxZero, gFxZero, Fx32(0x5000)));
        Vec3 d   = self->target->GetPos() - pos;
        if (Vec3_LengthSq(d) <= Fx32(0x9000) && self->icon != 0) {
            Player_CountDustCleaned(gState->f18);
            self->icon->on = 1;
            Dust_RemoveFromCurrentRoom(gState->f4530);
            if (found == 0) {
                Msg1e m1;
                Msg47 m2;
                Msg46 m3;
                CKillControllerParams_Ctor(&m1);
                CScaleControllerParams_Ctor(&m2);
                CFadeControllerParams_Ctor(&m3);
                Actor_PushController(self->target, 0x47, &m2, Actor_AddController(self->target, 0x1e, &m1, 0));
                ControllerParams_Dtor(&m3);
                ControllerParams_Dtor(&m2);
                ControllerParams_Dtor(&m1);
            } else {
                Msg1e m1;
                Msg3 m2;
                CKillControllerParams_Ctor(&m1);
                CAnimationControllerParams_Ctor(&m2);
                m2.f30 = 0x4c;
                m2.f10 = 0xd9;
                Actor_PushController(self->target, 0x1e, &m1, 0);
                Actor_PushController(self->target, 3, &m2, 0);
                ControllerParams_Dtor(&m2);
                ControllerParams_Dtor(&m1);
            }
            self->target = 0;
            if (found != 0) {
                Npc_CompleteQuestById(gState->slots, 0x863, 0x96d);
            }
        }
    }
    u16 keys = gPad->held;
    if ((keys & 0xf0) && moved != 0) {
        Actor_PlayAnim(self->player, 0x49, 1, 0, (keys & 0x80) ? 1 : 0);
        return;
    }
    Ent *pl = self->player;
    if (pl->action == 0x49 || pl->busy == 1) {
        Actor_PlayAnim(pl, 0x4a, 1, 1, 0);
    }
}
