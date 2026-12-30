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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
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
    Vec3() {}
    Vec3(const Fx32 &a, const Fx32 &b, const Fx32 &c) :
        x(a),
        y(b),
        z(c) {}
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

struct Actor {
    u8 pad0[0x1f8];
    u16 done : 1;
    u16 rest : 15;
};

struct Stat {
    u8 pad0[0x1a];
    u8 f1a;
    u8 f1b;
    s8 f1c;
};

struct Move {
    u16 f0;
    u16 anim;
    u8 pad[8];
};

struct Snd {
    u16 id;
    u16 delay;
};

struct Sub {
    virtual void f0();
};

struct Bar {
    Fx32 cur;
    Fx32 max;
    void Set(Fx32 x) {
        cur = x;
        if (cur < Fx32(0)) {
            cur = Fx32(0);
        }
        const Fx32 &m = max;
        if (cur > m) {
            cur = m;
        }
    }
};

struct Game {
    u8 pad[0x2164];
    Bar hp;
};

struct Pad {
    u16 f0;
    u16 held;
    u16 f4;
    u16 pressed;
};

struct Xform {
    Vec3 pos;
    u8 pad0c[0x64 - 0xc];
    u8 dirty;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct Battle {
    Vec3 cam;
    Vec3 dcam;
    s32 mode;
    Actor *a;
    Actor *b;
    Xform xf;
    Vec3 dpos;
    u8 pad98[4];
    Sub sub;
    u8 pada0[0xb8 - 0xa0];
    Move *moves;
    Stat *stat;
    s32 fc0;
    s32 sel;
    s32 fc8;
    s32 timer;
    u8 flags;
    u8 fd1;
    u8 fd2;
    u8 fd3;
    Fx32 hpA;
    Fx32 maxA;
    Fx32 hpB;
    Fx32 maxB;
    u16 snd[8];
    u16 delay[8];
};

extern "C" {
extern Pad *gPad;
extern u8 data_02125e7c[];
extern Game *gState;

void SocialGame_End(Battle *);
void SocialGame_UpdateCamera(Battle *);
void SocialGame_SetMode(Battle *, s32);
s32 Random_GetUpTo(s32);
s32 CActor_GetBasicAnim(Actor *, s32);
void Actor_PlayAnim(Actor *, s32, s32, s32, s32);
Snd *Npc_GetSocialVoice(Stat *, s32, s32);
void Sound_Play(s32);

static inline void Queue(Battle *o, u16 id, u16 delay) {
    s32 i;
    if (id == 0x2a0) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (o->delay[i] == 0) {
            if (id < 0x2a0) {
                o->snd[i]   = id;
                o->delay[i] = delay + 1;
            }
            return;
        }
    }
}

/* Advances the social game each frame: phases, timers, delayed sounds, and ends it when a bar is empty. B quits, L
 * and R rotate the camera. */
void SocialGame_Update(Battle *battle) {
    s32 i;

    if (gPad->pressed & 2) {
        SocialGame_End(battle);
        return;
    }
    switch (battle->mode) {
        case 0:
        case 1:
            break;
        case 7:
            battle->cam.x += battle->dcam.x;
            battle->cam.y += battle->dcam.y;
            battle->cam.z += battle->dcam.z;
            {
                const Vec3 &q = battle->xf.pos;
                battle->xf.SetPos(q + battle->dpos);
            }
            SocialGame_UpdateCamera(battle);
            battle->timer--;
            if (battle->timer == 0) {
                SocialGame_SetMode(battle, 2);
            }
            break;
        case 2:
            battle->timer--;
            if (battle->timer == 0) {
                s32 penalty = battle->stat->f1c;
                if (Random_GetUpTo(100) < data_02125e7c[battle->fd2] - penalty / 5) {
                    SocialGame_SetMode(battle, 3);
                } else {
                    SocialGame_SetMode(battle, 4);
                }
            } else if (battle->b->done == 1) {
                Actor_PlayAnim(battle->b, CActor_GetBasicAnim(battle->b, 1), 0, 1, 0);
            }
            break;
        case 3:
            if (battle->b->done == 1) {
                SocialGame_SetMode(battle, 2);
            }
            break;
        case 4:
            if (battle->b->done == 1) {
                s32 voiceIndex = battle->stat->f1a * 3;
                voiceIndex += battle->sel;
                Snd *voice = Npc_GetSocialVoice(battle->stat, voiceIndex, 1);
                Queue(battle, voice->id, voice->delay);
                Actor_PlayAnim(battle->b, battle->moves[battle->sel].anim + 1, 1, 1, 0);
            }
            battle->timer--;
            if (battle->timer == 0) {
                if (battle->mode == 1 && battle->sel == 3) {
                    SocialGame_SetMode(battle, 5);
                } else {
                    if (battle->sel == 3) {
                        battle->sel = Random_GetUpTo(0xff) & 1;
                        if (battle->sel == 3) {
                            battle->sel++;
                        }
                    }
                    SocialGame_SetMode(battle, 6);
                }
            }
            break;
        case 5:
        case 6:
            if (battle->a->done == 1) {
                battle->flags |= 1;
                Actor_PlayAnim(battle->a, 0, 1, 1, 0);
            }
            if (battle->b->done == 1) {
                battle->flags |= 2;
                Actor_PlayAnim(battle->b, CActor_GetBasicAnim(battle->b, 1), 1, 1, 0);
            }
            if ((battle->flags & 1) && (battle->flags & 2)) {
                if (battle->hpA <= Fx32(0) || battle->hpB <= Fx32(0)) {
                    SocialGame_End(battle);
                    return;
                }
                SocialGame_SetMode(battle, 2);
            }
            break;
    }
    gState->hp.Set(battle->hpA);
    battle->sub.f0();
    if (battle->mode != 7) {
        if (gPad->held & 0x200) {
            battle->cam.x += Fx32(0x199);
            SocialGame_UpdateCamera(battle);
        } else if (gPad->held & 0x100) {
            battle->cam.x -= Fx32(0x199);
            SocialGame_UpdateCamera(battle);
        }
    }
    for (i = 0; i < 8; i++) {
        if (battle->delay[i] != 0) {
            battle->delay[i]--;
            if (battle->delay[i] == 0) {
                Sound_Play(battle->snd[i]);
            }
        }
    }
}
}
