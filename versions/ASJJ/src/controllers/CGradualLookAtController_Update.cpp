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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    void DecRaw(s32 b) {
        v -= b;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(s32 ax, s32 ay) {
        x.v = ax;
        y.v = ay;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Obj {
    u8 pad0[0x78];
    Vec3 pos;
    Vec3 rot;
    u8 pad90[0xdc - 0x90];
    u8 dirty;

    void SetRotY(Fx32 y) {
        Vec3 r(rot.x, y, rot.z);
        if (r == rot) {
            return;
        }
        rot   = r;
        dirty = 1;
    }
};

struct Self {
    u8 pad0[0x13];
    u8 done;
    u8 pad14[0x28 - 0x14];
    Vec3 dest;
    u16 anim;
    Fx32 step;
    u8 f3c;
    u8 f3d;
    Obj *target;
    Obj *obj;
    u8 first;
};

extern "C" {
void Actor_PlayAnim(Obj *, s32, s32, s32, u8);
void Actor_FaceActor(Obj *, Obj *, s32);
void Actor_FacePosition(Obj *, Vec3 *, s32);
s32 FX_Atan2(s32, s32);
extern Fx32 gAngleZero;
extern Fx32 gAngle360Deg;
extern Fx32 gAngle45Deg;
extern Fx32 gAngle180Deg;
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(FX_Atan2(y.v, x.v));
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

/* Turns the actor around the Y axis by +0x38 radians per frame toward the aimed position or actor, then returns to
 * animation 0 and ends. */
extern "C" void CGradualLookAtController_Update(Self *self) {
    if (self->first) {
        if (self->target) {
            self->dest = self->target->pos;
        }
        if (self->anim != 0x135) {
            Actor_PlayAnim(self->obj, self->anim, 1, 1, 0);
        }
        self->first = 0;
    }
    Vec2 d(0, 0);
    d.x              = self->dest.x - self->obj->pos.x;
    d.y              = self->dest.z - self->obj->pos.z;
    Fx32 targetAngle = Atan2(d.x, d.y);
    if (self->f3c) {
        targetAngle.DecRaw(gAngle180Deg.v);
    }
    Fx32 cur       = self->obj->rot.y;
    Fx32 angleDiff = cur - targetAngle;
    angleDiff      = Wrap(angleDiff);
    if (angleDiff.v < 0x23b || angleDiff > Fx32(gAngle360Deg.v - 0x23b)) {
        cur = targetAngle;
        if (self->f3d) {
            if (self->target) {
                Actor_FaceActor(self->obj, self->target, 0);
            } else {
                Actor_FacePosition(self->obj, &self->dest, 0);
            }
        }
        Actor_PlayAnim(self->obj, 0, 1, 1, 0);
        self->done = 1;
    } else if (angleDiff.v < gAngle45Deg.v || (angleDiff.v >= gAngle45Deg.v && angleDiff.v <= gAngle180Deg.v)) {
        cur -= self->step;
    } else {
        cur += self->step;
    }
    self->obj->SetRotY(cur);
}
