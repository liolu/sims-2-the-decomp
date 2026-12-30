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
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
};

struct Actor {
    u8 pad0[0xc];
    u16 kind;
    u8 pad1[0x78 - 0xe];
    Vec3 pos;
    u8 pad2[0x148 - 0x84];
    s8 f148;
    u8 pad3[0x1f8 - 0x149];
    u16 done : 1;
    u16 rest : 15;
    u8 pad4[0x1fe - 0x1fa];
    u16 anim;
};

struct Input {
    u8 pad0[4];
    s32 f4;
    u8 pad1[4];
    Actor *target;
    u8 pad2;
    u8 f11;
    u8 f12;
};

struct Self {
    void *vt;
    Actor *owner;
    u8 pad0[0x2c - 8];
    s32 f2c;
    u8 pad1;
    u8 f31;
    u8 pad2[2];
    Input *in;
};

struct Spray {
    u8 pad0[0x30];
    Fx32 f30;
    Fx32 f34;
    Fx32 f38;
    Fx32 f3c;
    u8 pad1[0x1d4 - 0x40];
    u8 on;
};

struct Arg {
    Actor *who;
    s32 v;
};

struct Game {
    u8 pad0[0x18];
    Fx32 f18;
    Fx32 f1c;
    u8 pad1[0x2160 - 0x20];
    u8 f2158;
};

struct Pad {
    u16 f0;
    u16 held;
    u16 f4;
    u16 pressed;
};

struct Cam {
    u8 pad0[0x264];
    s32 cur;
    s32 prev;
    void Set(s32 x);
};

extern "C" void Camera_OnStateChange(Cam *);

inline void Cam::Set(s32 x) {
    prev = cur;
    cur  = x;
    Camera_OnStateChange(this);
}

extern "C" {
extern Cam gCamera;
extern Spray **gParticleEffects;
extern Game *gState;
extern Pad *gPad;

void Player_MoveCameraRelative(Actor *, s32, s32);
void Player_MoveTankStyle(Actor *, s32);
void Actor_FacePosition(Actor *, Vec3 *, s32);
s32 Particle_FindEffect(Spray **, s32);
void Particle_StartEffect(Spray **, s32, Arg *);
void Actor_PlayAnim(Actor *, s32, s32, s32, s32);

/* Water gun mode: movement, aiming at the target, water jet, then drains the water State+0x18 (0x199 per frame)
 * and the pressure +0x1C (0x800). */
void CWatergunController_UpdateShooting(Self *self) {
    if (self->f31 != 0) {
        Player_MoveCameraRelative(self->owner, 1, 0);
    } else {
        Player_MoveTankStyle(self->owner, 1);
    }
    if (self->in != NULL && self->in->target != NULL && self->in->target->f148 == 1 && self->in->target->kind == 0xb) {
        self->in->target = 0;
        gCamera.Set(self->f2c);
        self->in->f4 = -1;
    }
    if (self->in != NULL && self->in->target != NULL) {
        Actor_FacePosition(self->owner, &self->in->target->pos, 0);
    }
    if (self->in != NULL) {
        if (self->in->f12 != 0 && Particle_FindEffect(gParticleEffects, 1) == 2) {
            Actor *t = self->in->target;
            if (t != NULL) {
                Arg a;
                a.who = t;
                a.v   = 0x64;
                Particle_StartEffect(gParticleEffects, 1, &a);
            }
        }
        if (self->in->f11 != 0 && gState->f18 > Fx32(0)) {
            Spray *s = gParticleEffects[Particle_FindEffect(gParticleEffects, 3)];
            s->on    = 1;
            s->f38   = (gState->f1c * Fx32(0xa000) + Fx32(0x199)) * Fx32(8);
            s->f3c   = (gState->f1c * Fx32(0xa000) + Fx32(0x199)) * Fx32(8);
            s->f30   = Fx32(0x40) + Fx32(0x2000) / (gState->f1c + Fx32(0x28));
            s->f34   = Fx32(0x10);
            gState->f18 -= Fx32(0x199);
            gState->f1c -= Fx32(0x800);
            if (gState->f1c <= Fx32(0)) {
                gState->f1c = Fx32(0);
            }
        } else {
            gParticleEffects[Particle_FindEffect(gParticleEffects, 3)]->on = 0;
        }
    }
    if (gPad->pressed & 2) {
        gState->f2158 = !gState->f2158;
    }
    if (gPad->held & 0xf0) {
        if (gState->f2158 == 0) {
            if (self->owner->anim != 0x41) {
                Actor_PlayAnim(self->owner, 0x41, 1, 1, 0);
            }
        } else {
            if (self->owner->anim != 0x42) {
                Actor_PlayAnim(self->owner, 0x42, 1, 1, 0);
            }
        }
    } else {
        if (gPad->held & 1) {
            Actor_PlayAnim(self->owner, 0x45, 1, 1, 0);
        }
        if (self->owner->anim == 0x41 || self->owner->anim == 0x42 || self->owner->done == 1) {
            Actor_PlayAnim(self->owner, 0x44, 1, 1, 0);
        }
    }
}
}
