/* compiler: 1.2/sp2p3 */
#include "game.h"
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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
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
    void SetY(Fx32 y) {
        SetPos(Vec3(pos.x, y, pos.z));
    }
};

struct Money {
    s32 cur;
    s32 gain;
    s32 loss;
    u8 flag;
    void Add(s32 d) {
        cur += d;
        if (cur > 0xF423F) {
            cur = 0xF423F;
        } else if (cur < 0) {
            cur = 0;
        }
        if (d > 0) {
            flag = 1;
            gain += d;
            if (gain > 0xF423F || gain < 0) {
                gain = 0xF423F;
            }
        } else {
            loss -= d;
            if (loss > 0xF423F || loss < 0) {
                loss = 0xF423F;
            }
        }
    }
};

struct Actor {
    u8 pad0[0x78];
    Vec3 pos;
    u8 pad84[0xe0 - 0x84];
    u8 queue[0x1a4 - 0xe0];
    u8 pal[4];
};

struct Spot {
    u8 pad[4];
    Vec3 pos;
};

struct World {
    u8 pad[0xf8];
    Actor *player;
};

struct Cam {
    u8 pad0[0x23c];
    Vec3 *follow;
    u8 pad240[0x26c - 0x240];
    Fx32 f26c;
    Fx32 f270;
    Fx32 f274;
    Fx32 f278;
    void SetZoom(const Fx32 &a, const Fx32 &b, const Fx32 &c, const Fx32 &d) {
        f26c = a;
        f270 = b;
        f274 = c;
        f278 = d;
    }
};

struct Msg03 {
    u8 base[0x10];
    u8 pad[0x30 - 0x10];
    u16 anim;
    u8 rest[0x3c - 0x32];
};

struct Msg21 {
    u8 base[0x10];
    Actor *actor;
    u16 id;
    Actor *arg;
};

struct Msg08 {
    u8 base[0x10];
    u8 pad10[0x1c - 0x10];
    u16 f1c;
    u8 pad1e[0x2c - 0x1e];
    s32 f2c;
    u16 f30;
    u8 rest[0x48 - 0x32];
};

struct Msg10 {
    u8 base[0x10];
    Vec3 pos;
    u8 rest[0x30 - 0x1c];
};

struct Msg1b {
    u8 base[0x10];
    Vec3 pos;
    s32 f1c;
    s32 f20;
    Fx32 a;
    Fx32 b;
    u16 h2c;
    u8 c2e;
    u8 c2f;
    u8 rest[4];
};

struct Mode {
    void (*enter)(Actor *, s32);
    void (*update)(void);
    void (*leave)(void);
};

struct Self {
    void *vt;
    Actor *actor;
    u8 pad8[0x28 - 8];
    u8 mode;
    u8 pad29[3];
    u8 state;
    u8 pad2d[3];
    Xform xf;
    u8 f98;
};

static inline bool IsSpecial(u8 m) {
    switch (m) {
        case 3:
        case 5:
        case 6:
            return true;
    }
    return false;
}

extern "C" {
extern GameState *gState;
extern World *gWorld;
extern Cam gCamera;
extern Mode gArcadeModes[];
extern u8 data_0211e1f8[];
void CAnimationControllerParams_Ctor(Msg03 *);
void CMessageControllerParams_Ctor(Msg21 *);
void CWaitForControllerParams_Ctor(Msg08 *);
void CGradualLookAtControllerParams_Ctor(Msg10 *);
void CWaypointControllerParams_Ctor(Msg1b *);
void CControllerManager_PushController(void *, s32, void *, s32);
void Actor_PushController(Actor *, s32, void *, s32);
Spot *Actor_FindNearestUsePoint(Actor *, const Vec3 *);
void ControllerParams_Dtor(void *);
s32 Sound_PlayAt(s32, const Vec3 *);
void ModelRes_LoadPaletteData(void *, s32, void *, s32, s32, s32);

/* Message 0xA: the player comes to play; 0x33: takes 1 simoleon, zooms the camera and starts the game; 0x34: quits
 * and restores the camera. */
s32 CArcadeController_OnMessage(Self *self, s32 msg, Actor *visitor) {
    u8 gameMode;
    switch (msg) {
        case 10: {
            Msg03 animParams;
            Msg21 messageParams;
            Msg08 waitParams;
            Msg10 lookParams;
            Msg1b waypointParams;
            CAnimationControllerParams_Ctor(&animParams);
            CMessageControllerParams_Ctor(&messageParams);
            CWaitForControllerParams_Ctor(&waitParams);
            CGradualLookAtControllerParams_Ctor(&lookParams);
            CWaypointControllerParams_Ctor(&waypointParams);
            animParams.anim = 0x1a;
            CControllerManager_PushController(visitor->queue, 3, &animParams, 0);
            messageParams.actor = self->actor;
            messageParams.id    = 0x34;
            messageParams.arg   = self->actor;
            CControllerManager_PushController(visitor->queue, 0x21, &messageParams, 0);
            waitParams.f30 = 0x19;
            waitParams.f1c = 0;
            waitParams.f2c = 0;
            CControllerManager_PushController(visitor->queue, 8, &waitParams, 0);
            animParams.anim = 0x18;
            CControllerManager_PushController(visitor->queue, 3, &animParams, 0);
            messageParams.id  = 0x33;
            messageParams.arg = self->actor;
            CControllerManager_PushController(visitor->queue, 0x21, &messageParams, 0);
            lookParams.pos = self->actor->pos;
            Actor_PushController(visitor, 0x10, &lookParams, 0);
            Spot *usePoint     = Actor_FindNearestUsePoint(self->actor, &visitor->pos);
            waypointParams.pos = usePoint->pos;
            waypointParams.a   = Fx32(0x1000);
            waypointParams.c2e = 1;
            Actor_PushController(visitor, 0x1b, &waypointParams, 0);
            ControllerParams_Dtor(&waypointParams);
            ControllerParams_Dtor(&lookParams);
            ControllerParams_Dtor(&waitParams);
            ControllerParams_Dtor(&messageParams);
            ControllerParams_Dtor(&animParams);
            return 0;
        }
        case 0x33:
            ((Money *) &gState->money)->Add(-1);
            Sound_PlayAt(0x15c, &self->actor->pos);
            self->xf.SetPos(self->actor->pos);
            self->xf.SetY(self->xf.pos.y + Fx32(0x7000));
            gCamera.follow = &self->xf.pos;
            gCamera.f26c   = Fx32(0x7000);
            gCamera.f270   = Fx32(0x4000);
            gCamera.f274   = Fx32(0xb000);
            gCamera.f278   = Fx32(0x7000);
            gameMode       = self->mode;
            if (IsSpecial(gameMode)) {
                gArcadeModes[gameMode].leave();
            }
            gArcadeModes[self->mode].enter(self->actor, 0);
            self->state = 2;
            return 0;
        case 0x34:
            gArcadeModes[self->mode].leave();
            self->state = 0;
            ModelRes_LoadPaletteData(self->actor->pal, 1, data_0211e1f8, 8, 0, 0);
            gCamera.follow = &gWorld->player->pos;
            gCamera.f26c   = Fx32(0x2a000);
            gCamera.f270   = Fx32(0x9000);
            gCamera.f274   = Fx32(0x10000);
            gCamera.f278   = Fx32(0x1e000);
            gArcadeModes[self->mode].enter(self->actor, 1);
            gArcadeModes[self->mode].update();
            self->f98 = 1;
            return 0;
    }
    return 0;
}
}
