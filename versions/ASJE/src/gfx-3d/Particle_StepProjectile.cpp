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
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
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
    Fx32 &operator*=(Fx32 b) {
        *this = Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
        return *this;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

extern "C" {
s32 FX_Sqrt(s32);
s32 FX_Atan2(s32, s32);
}

static inline Fx32 Sqrt(Fx32 a) {
    return Fx32(FX_Sqrt(a.v));
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(FX_Atan2(y.v, x.v));
}

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3(const Vec3 &b) {
        Copy(b);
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
    void Scale(const Fx32 &s) {
        x = x * s;
        y = y * s;
        z = z * s;
    }
    Vec3 &operator*=(const Fx32 &s) {
        Scale(s);
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
    Fx32 Pitch() const {
        return Atan2(y, Sqrt(x * x + z * z));
    }
    Fx32 Yaw() const {
        return Atan2(x, z);
    }
};

struct Def {
    u8 pad0[0x2c];
    Fx32 accel;
    Fx32 vy;
    Fx32 vx;
    u8 pad38[4];
    Fx32 vz;
};

struct Shot {
    Vec3 pos;
    Vec3 vel;
    u8 pad18[0x24 - 0x18];
    Vec3 rot;
    Fx32 time;
    Fx32 vy;
    u8 pad38[8];
    Def *def;
};

struct Xform {
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    s32 mtx[16];
    u8 dirty;

    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct Actor {
    u8 pad0[0xa];
    u16 id;
    u16 type;
    u8 pade[0x78 - 0xe];
    Xform xf;
    u8 pade0[0x128 - 0xe0];
    u8 props[0x148 - 0x128];
    s8 hits;

    const Vec3 &GetPos() const {
        return xf.pos;
    }
    void SetPos(const Vec3 &p) {
        xf.SetPos(p);
    }
};

struct World {
    u8 pad[0xf8];
    Actor *player;
    Actor *GetPlayer() const {
        return player;
    }
};

struct Slot {
    u8 pad[0x2c];
};

struct Quest {
    u8 state;
};

struct Game {
    u8 pad0[0x2158];
    u8 f2158;
    u8 pad2159[0x21dc - 0x2159];
    Slot slots[57];
    u8 pad2ba8[0x2f78 - 0x2ba8];
    Quest quest;
};

struct Pad {
    u16 trig;
    u16 held;
};

extern "C" {
extern Pad *gPad;
extern Game *gState;
extern World *gWorld;
extern s32 gGame;
void Vec3_RotateY(Vec3 *, const Fx32 &);
void Vec2_Rotate(Vec3 *, const Fx32 &);
void Vec3_RotateX(Vec3 *, const Fx32 &);
Fx32 Vec3_LengthSq(const Vec3 &);
Actor *World_FindNearestActor(World *, Actor *, s32, s32, Fx32, s32, s32);
void Sound_Play(s32);
s32 State_GetFlag(Game *, s32);
void State_SetFlag(Game *, s32, s32);
void CControllerManager_SendMessage(void *, s32, void *, s32);
void Npc_SetMood(Slot *, u8, s32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
s32 Goal_IsUnlocked(Quest *, s32);
}

static inline s32 IsNone(u16 id) {
    return id == 0;
}

/* Per-frame update of a thrown shot. The first frame turns the launch velocity by the stored angles; then the shot
   moves, falls and faces its direction. The player is moved to the shot for a moment to find the nearest actor, which
   takes a hit when it is close enough. Returns 1 when the shot is finished. */

/* Advances a projectile and hits any actor closer than 4 units: counter +0x148, sound 0x101, flags 0x10 or 0x2A. */
extern "C" s32 Particle_StepProjectile(Shot *o) {
    if (o->vy == Fx32(0)) {
        Vec3 rot = o->vel;
        o->vy    = o->def->vy;
        o->vel.x = -o->def->vx;
        o->vel.z = -o->def->vz;
        if (gPad->held & 0xf0) {
            Fx32 boost;
            boost = Fx32(0x6a0);
            if (gState->f2158 != 0) {
                boost *= Fx32(0x3000);
            }
            o->vel *= boost + Fx32(0x1000);
        }
        Vec3_RotateY(&o->vel, rot.y);
        Vec2_Rotate(&o->vel, rot.z);
        Vec3_RotateX(&o->vel, rot.x);
    }
    o->pos.y -= o->vy;
    o->pos.x -= o->vel.x;
    o->pos.z -= o->vel.z;
    o->vy += o->def->accel;
    o->time -= Fx32(0x1000);
    Vec3 dir     = o->vel;
    dir.y        = o->vy;
    o->rot.y     = dir.Yaw();
    o->rot.x     = -dir.Pitch();
    Vec3 heroPos = gWorld->GetPlayer()->GetPos();
    gWorld->GetPlayer()->SetPos(o->pos);
    Actor *victim = World_FindNearestActor(gWorld, gWorld->GetPlayer(), -1, -1, Fx32(0x384000), -1, 1);
    gWorld->GetPlayer()->SetPos(heroPos);
    if (victim != 0) {
        Vec3 p(o->pos);
        p.y = Fx32(0);
        Vec3 t(victim->GetPos());
        t.y       = Fx32(0);
        Vec3 diff = p - t;
        if (Vec3_LengthSq(diff) <= Fx32(0x10000)) {
            if (victim->type == 0xb || victim->id == 0 || victim->id == 0x20 || victim->id == 0x21 || victim->id == 0x22 ||
                victim->id == 0x23 || victim->id == 1 || victim->id == 0x38) {
                victim->hits--;
                if (victim->hits == 0) {
                    if (victim->id == 0x104) {
                        victim->hits = 0x14;
                        Sound_Play(0x101);
                    } else if (victim->id == 0x38 && State_GetFlag(gState, 0xf) != 0 && State_GetFlag(gState, 0x10) == 0) {
                        State_SetFlag(gState, 0x10, 1);
                    } else {
                        victim->hits = -1;
                        CControllerManager_SendMessage(victim->props, 0x5d, 0, 2);
                    }
                }
            } else if (victim->type == 2 && victim->id <= 0x17) {
                victim->hits--;
                if (victim->hits == 0) {
                    victim->hits = 0x14;
                    Sound_Play(0x101);
                    if (IsNone(victim->id) != 1) {
                        Npc_SetMood(&gState->slots[victim->id], 1, 1);
                    }
                    if (victim->id == 1 && State_GetFlag(gState, 0xf) != 0) {
                        if (State_GetFlag(gState, 0x10) == 0) {
                            State_SetFlag(gState, 0x10, 1);
                            Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
                        }
                    } else if (victim->id == 0xc && gState->quest.state == 3 && Goal_IsUnlocked(&gState->quest, 0x1d) != 0) {
                        State_SetFlag(gState, 0x2a, 1);
                    }
                }
            }
            o->time = Fx32(0);
        }
    }
    return (o->time.v >> 12) <= 0;
}
