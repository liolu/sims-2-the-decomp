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
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
};

struct Part {
    virtual ~Part();
};

struct Actor {
    void *vt;
    u32 flags;
    u8 pad8[8];
    Vec3 pos;
    Actor *held;
    u8 pad20[0x110];
    Part *part;
    u8 pad134[0x18];
    u8 anim[0xc8];
};

struct Msg {
    u8 raw[0x1c];
    u16 f1c;
    u8 raw2[0x2e];
};

union ArgA {
    s32 raw;
    struct {
        u16 list;
        u8 f2;
        u8 f3;
    } s;
};

union ArgB {
    s32 raw;
    struct {
        u16 f0;
        u8 who;
        u8 b0 : 1;
        u8 b1 : 1;
        u8 b2 : 1;
    } s;
};

struct Self {
    void *vt;
    u8 pad4[0x20];
    Actor *f24;
    Actor *f28;
    s32 f2c;
    s32 f30;
    u16 f34;
    u16 f36;
    u16 f38;
    u16 f3a;
    u8 f3c;
    u8 f3d;
    u8 f3e;
    u8 f3f;
    u8 f40;
    u8 f41;
    u8 f42;
};

struct World {
    u8 pad0[0xf8];
    Actor *player;
};

extern "C" {
void CMenu_Ctor(void *, s32, void *, s32, s32);
void State_SetInputLock(Actor *, s32, s32);
void ModelAnim_Freeze(void *);
void Actor_PlayAnim(Actor *, s32, s32, s32, s32);
s32 Hotel_IsStatueOfferingActive(void *);
s32 State_GetFlag(void *, s32);
void CWaitForControllerParams_Ctor(void *);
void Actor_PushController(Actor *, s32, void *, s32);
void Actor_FaceActor(Actor *, Actor *, s32);
void ControllerParams_Dtor(void *);
void Sound_Play(s32);
void *Mem_New(s32, s32, s32);
Actor *CActorObject_CtorFromId(void *, s32);
extern u8 CTextConversationMenu_vtable[];
extern u8 *gState;
extern World *gWorld;
extern s32 gScreen;

/* Constructor of menu 14: actor is the blocked actor, listArg packs the conversation number, group and script,
 * optionArg the final flag, character and options (bit 0 = phone). */
Self *CTextConversationMenu_Ctor(Self *self, Actor *actor, s32 listArg, s32 optionArg) {
    Actor *phoneProp;

    CMenu_Ctor(self, 0xe, actor, listArg, optionArg);
    self->vt  = CTextConversationMenu_vtable;
    self->f30 = 0;
    self->f42 = 0;

    ArgA listBits;
    ArgB optionBits;
    listBits.raw   = listArg;
    optionBits.raw = optionArg;
    self->f34      = listBits.s.list;
    self->f3d      = listBits.s.f2;
    self->f3e      = listBits.s.f3;
    self->f3c      = optionBits.s.who;
    self->f38      = optionBits.s.f0;
    self->f3f      = optionBits.s.b0;
    self->f36      = 0;
    self->f40      = optionBits.s.b1;
    self->f41      = optionBits.s.b2;
    self->f3a      = 1;

    if (actor == 0) {
        self->f24 = 0;
    } else {
        self->f24 = actor;
        State_SetInputLock(self->f24, 1, 0);
        self->f24->pos = Vec3(0, 0, 0);
        ModelAnim_Freeze(self->f24->anim);
        Actor_PlayAnim(self->f24, 0, 1, 1, 0);
    }

    if (self->f3c != 0x3f) {
        if (self->f3c != 0xd || Hotel_IsStatueOfferingActive(((GameState *) gState)->hotel) != 0 ||
            State_GetFlag(gState, 0x26) == 0) {
            self->f28 = *(Actor **) (gState + self->f3c * 0x2c + 0x2200);
            if (self->f28 != 0) {
                Msg waitParams;
                CWaitForControllerParams_Ctor(&waitParams);
                waitParams.f1c = 0;
                Actor_PushController(self->f28, 8, &waitParams, 0);
                Actor_FaceActor(self->f28, gWorld->player, 0);
                ControllerParams_Dtor(&waitParams);
            }
        }
    } else {
        self->f28 = 0;
    }

    if (self->f3f == 1) {
        Sound_Play(0xc7);
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        Actor_PlayAnim(gWorld->player, 0x24, 0, 1, 0);
        if (gWorld->player->held != 0) {
            gWorld->player->held->flags |= 0x82;
            if (gWorld->player->held->part != 0) {
                delete gWorld->player->held->part;
                gWorld->player->held->part = 0;
            }
        }
        phoneProp = (Actor *) Mem_New(0x214, 3, 4);
        if (phoneProp != 0) {
            phoneProp = CActorObject_CtorFromId(phoneProp, 0xfd);
        }
        gWorld->player->held = phoneProp;
        gWorld->player->held->flags &= ~4;
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
    }
    return self;
}
}
