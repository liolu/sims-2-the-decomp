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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = *this * b;
        return *this;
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
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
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
    Rot(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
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

struct Handler {
    virtual ~Handler();
};

struct Icon {
    void *obj;
    u16 active : 1;
    u16 kind : 4;
};

struct Ent {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u16 type;
    u8 padE[0x1c - 0xe];
    Ent *held;
    u8 pad20[0x78 - 0x20];
    Vec3 pos;
    Rot rot;
    Vec3 scale;
    s32 mtx[16];
    u8 dirty;
    u8 padDD[0x128 - 0xdd];
    u8 props[8];
    Handler *handler;
    u8 pad134[0x1f8 - 0x134];
    u16 playing : 1;
    u8 pad1fa[0x1fe - 0x1fa];
    u16 anim;
    u8 pad200[0x214 - 0x200];
    Icon icon;

    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetPosY(Fx32 y) {
        SetPos(Vec3(pos.x, y, pos.z));
    }
    void SetY(const Fx32 &y) {
        SetPosY(y);
    }
    void ApplyRot(const Rot &r) {
        if (r != rot) {
            rot   = r;
            dirty = 1;
        }
    }
    void SetRot(const Rot &r) {
        ApplyRot(r);
    }
    void SetRotY(Fx32 ry) {
        SetRot(Rot(rot.x, ry, rot.z));
    }
};

struct Shared {
    u8 cmd;
    u8 pad1[3];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
};

struct Target {
    Ent *ent;
    s16 time;
};

struct Self {
    void *vt;
    Ent *player;
    u8 pad8[0x28 - 8];
    Shared *room;
    u8 camState;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    Fx32 baseAngle;
    Target targets[4];

    bool HasTargets() const {
        for (u8 i = 0; i < 4; i++) {
            if (targets[i].ent != NULL) {
                return true;
            }
        }
        return false;
    }
};

struct MsgAnim {
    u8 base[0x10];
    s32 f10;
    u8 pad14[0x30 - 0x14];
    u16 anim;
    u8 rest[0x3c - 0x32];
};

struct Msg1e {
    u8 base[0x10];
    s32 f10;
    u8 f14;
};

struct Msg21 {
    u8 base[0x10];
    Ent *target;
    u16 kind;
    s32 f18;
};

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

struct World {
    u8 pad[0xf8];
    Ent *player;
};

struct Game {
    u8 pad[0x2158];
    u8 f2158;
};

struct Pad {
    u16 f0;
    u16 held;
    u16 f4;
    u16 trig;
};

struct Cam;
extern "C" void Camera_OnStateChange(Cam *);

struct Cam {
    u8 pad[0x264];
    s32 state;
    s32 prev;
    void SetState(s32 s) {
        prev  = state;
        state = s;
        Camera_OnStateChange(this);
    }
};

extern "C" {
extern s32 gScreen;
extern Cam gCamera;
extern World *gWorld;
extern Pad *gPad;
extern Game *gState;
void Player_MoveCameraRelative(Ent *, s32, s32);
s32 Player_MoveTankStyle(Ent *, s32);
void CControllerManager_SendMessage(void *, s32, void *, s32);
void Bubble_Hide(Icon *);
void Actor_PlayAnim(Ent *, s32, s32, s32, u8);
void *Mem_New(s32, s32, s32);
Ent *CActorObject_CtorFromId(void *, s32);
void CAnimationControllerParams_Ctor(MsgAnim *);
void CKillControllerParams_Ctor(Msg1e *);
void CMessageControllerParams_Ctor(Msg21 *);
void CMoveToControllerParams_Ctor(WalkEvt *);
void Actor_PushController(Ent *, s32, void *, Self *);
void ControllerParams_Dtor(void *);
void CCrimeController_UpdateScareButton(Self *);
void CCrimeController_UpdateThrowButton(Self *);
void CCrimeController_UpdateCaptureButton(Self *);
void CCrimeController_ScareGoons(Self *);
void CCrimeController_UpdateAim(Self *);
Ent *World_FindNearestActor(World *, Ent *, s32, s32, Fx32, s32, s32);
void Actor_FacePosition(Ent *, Vec3 *, s32);
u32 CActor_GetBasicAnim(Ent *, s32);
}

static inline void Toggle() {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

static inline void Destroy(Handler *h) {
    delete h;
}

static inline Ent *FindNearest(Self *self) {
    return World_FindNearestActor(gWorld, self->player, 2, -1, Fx32(0x64000), 9, 1);
}

/* Per-frame update: moves the player, expires the captured targets, then runs the command of the shared block
   (1 = take out the held item and start aiming, 3 = stop aiming and pull in the targets) and picks the player
   animation. */

/* Core of the anti-goon minigame: movement, aiming and throwing the Rat-A-Rang (object 0x10E) at up to 4 targets,
 * shout, capture within 10 units and menu buttons. */
extern "C" void CCrimeController_UpdateActive(Self *self) {
    if (self->f2e == 0) {
        if (self->f2f != 0) {
            Player_MoveCameraRelative(self->player, 1, 0);
        } else {
            Player_MoveTankStyle(self->player, 1);
        }
    }
    for (u8 i = 0; i < 4; i++) {
        if (self->targets[i].ent != NULL) {
            u8 done = 0;
            CControllerManager_SendMessage(self->targets[i].ent->props, 0x49, &done, 2);
            if (done != 0) {
                Bubble_Hide(&self->targets[i].ent->icon);
                self->targets[i].ent = 0;
            } else if (self->targets[i].time-- <= 0) {
                self->targets[i].ent = 0;
            }
        }
    }
    Toggle();
    u8 cmd = self->room->cmd;
    Toggle();
    if (cmd == 1) {
        self->camState = gCamera.state;
        gCamera.SetState(8);
        self->f2e = 1;
        Actor_PlayAnim(self->player, 0x98, 0, 1, 0);
        self->baseAngle = self->player->rot.y;
        Ent *p          = (Ent *) Mem_New(0x214, 3, 4);
        if (p != NULL) {
            p = CActorObject_CtorFromId(p, 0x10e);
        }
        self->player->held = p;
        self->player->held->flags &= ~4;
    } else if (cmd == 3) {
        gCamera.SetState(9);
        self->f2e = 0;
        self->player->SetRotY(self->baseAngle);
        if (self->HasTargets()) {
            Toggle();
            self->room->f9 = 1;
            Toggle();
            MsgAnim anim;
            CAnimationControllerParams_Ctor(&anim);
            anim.anim = 0x9a;
            anim.f10  = 0x109;
            Actor_PushController(self->player, 3, &anim, self);
            anim.f10           = -1;
            Ent *held          = self->player->held;
            self->player->held = 0;
            Actor_PlayAnim(held, 3, 0, 1, 0);
            held->SetY(self->player->pos.y + Fx32(0xa000));
            Msg1e killParams;
            Msg21 messageParams;
            CKillControllerParams_Ctor(&killParams);
            CMessageControllerParams_Ctor(&messageParams);
            Actor_PushController(held, 0x1e, &killParams, 0);
            for (u8 i = 0; i < 4; i++) {
                if (self->targets[i].ent != NULL) {
                    WalkEvt walk;
                    CMoveToControllerParams_Ctor(&walk);
                    messageParams.target = self->targets[i].ent;
                    messageParams.kind   = 0x45;
                    Actor_PushController(held, 0x21, &messageParams, self);
                    walk.pos = self->targets[i].ent->GetPos();
                    walk.pos.y += Fx32(0xa000);
                    walk.f27 = 0;
                    walk.f20 *= Fx32(0x4000);
                    Actor_PushController(held, 6, &walk, self);
                    CControllerManager_SendMessage(self->targets[i].ent->props, 0x43, NULL, 2);
                    self->targets[i].ent = 0;
                    ControllerParams_Dtor(&walk);
                }
            }
            ControllerParams_Dtor(&messageParams);
            ControllerParams_Dtor(&killParams);
            ControllerParams_Dtor(&anim);
        } else {
            if (self->player->held != NULL) {
                self->player->held->flags |= 0x82;
                if (self->player->held->handler != NULL) {
                    Destroy(self->player->held->handler);
                    self->player->held->handler = 0;
                }
                self->player->held = 0;
            }
        }
    }
    CCrimeController_UpdateScareButton(self);
    CCrimeController_UpdateThrowButton(self);
    CCrimeController_UpdateCaptureButton(self);
    Toggle();
    u8 scarePressed   = self->room->f7;
    u8 capturePressed = self->room->f8;
    Toggle();
    if (scarePressed != 0) {
        CCrimeController_ScareGoons(self);
    }
    if (capturePressed != 0) {
        Ent *goon = FindNearest(self);
        if (goon != NULL) {
            Actor_FacePosition(self->player, &goon->pos, 0);
            MsgAnim anim;
            CAnimationControllerParams_Ctor(&anim);
            anim.anim = 0x9b;
            Actor_PushController(self->player, 3, &anim, self);
            CControllerManager_SendMessage(goon->props, 0x46, NULL, 2);
            ControllerParams_Dtor(&anim);
        }
    }
    if (self->f2e != 0) {
        CCrimeController_UpdateAim(self);
    }
    if (self->f2d == 0 && self->f2e == 0) {
        if (gPad->trig & 2) {
            gState->f2158 = !gState->f2158;
        }
        if (gPad->held & 0xf0) {
            if (gState->f2158 == 0) {
                Actor_PlayAnim(self->player, CActor_GetBasicAnim(self->player, 0), 1, 0, 0);
            } else {
                Actor_PlayAnim(self->player, CActor_GetBasicAnim(self->player, 5), 1, 0, 0);
            }
        } else {
            Actor_PlayAnim(self->player, CActor_GetBasicAnim(self->player, 1), 1, 0, 0);
        }
    } else if (self->f2d == 0 && self->f2e != 0) {
        Ent *hero = self->player;
        if (hero->playing == 1 && (hero->anim == 0x98 || hero->anim == 0x9a)) {
            Actor_PlayAnim(hero, 0x99, 1, 0, 0);
        }
    }
}
