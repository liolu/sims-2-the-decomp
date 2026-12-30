/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Div(s32, s32);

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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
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
        return Vec3(x.v + b.x.v, (y + b.y).v, (z + b.z).v);
    }
    Vec3 operator*(const Fx32 &s) const {
        return Vec3((x * s).v, (y * s).v, (z * s).v);
    }
    bool operator!=(const Vec3 &b) const {
        bool r = false;
        if (x != b.x || y != b.y || z != b.z) {
            r = true;
        }
        return r;
    }
};

struct Anim {
    virtual void f0();
    virtual void f1();
    u8 pad4[0x1c - 4];
    u8 on;
};

struct Ent {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0x90 - 8];
    Vec3 pos;
    u8 pad9c[0xdc - 0x9c];
    u8 dirty;
    u8 paddd[0x130 - 0xdd];
    Anim *anim;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
};

struct Mgr {
    s32 f0;
    s32 state;
};

struct Game {
    u8 pad[0xdac];
    Mgr *mgr;
};

struct Act {
    u8 pad0[0x13];
    u8 done;
    u8 pad14[0x28 - 0x14];
    Ent *ent;
    Vec3 from;
    Vec3 to;
    s32 f44;
    u8 back;
    u8 f49;
    u8 f4a;
    s32 cnt;
    s32 dur;
    u8 f54;
};

extern "C" {
extern Game *gGame;
void GPMenu_CCore_RemoveTarget(Mgr *, Ent *);
}

static inline void Notify(Ent *e) {
    Mgr *m = gGame->mgr;
    s32 st;
    if (m != 0) {
        st = m->state;
    } else {
        st = 0x32;
    }
    if (st == 0xc) {
        GPMenu_CCore_RemoveTarget(m, e);
    }
}

static inline void Move(Ent *e, const Vec3 &p) {
    e->SetPos(p);
}

/* Interpolates the actor's scale (+0x90) from +0x2C to +0x38 over the duration, disabling or deleting its
 * interaction if asked. */
extern "C" void CScaleController_Update(Act *self) {
    Ent *target = self->ent;
    Vec3 pos(0, 0, 0);
    Fx32 ratio;
    if (target->anim != 0) {
        if (self->f49 != 0 && target->anim->on != 0) {
            target->anim->on = 0;
            Notify(target);
        }
        if (self->f4a != 0) {
            if (target->anim != 0) {
                target->anim->f1();
            }
            target->anim = 0;
            Notify(target);
        }
    }
    target->flags |= 1;
    self->cnt++;
    ratio = Fx32(self->cnt << 12) / Fx32(self->dur << 12);
    if (self->back != 0) {
        ratio = Fx32(0x1000) - ratio;
    }
    pos = self->to * ratio + self->from * (Fx32(0x1000) - ratio);
    Move(target, pos);
    if (self->cnt < self->dur) {
        return;
    }
    if (self->f49 != 0 && target->anim != 0 && target->anim->on == 0) {
        target->anim->on = self->f54;
    }
    self->done = 1;
}
