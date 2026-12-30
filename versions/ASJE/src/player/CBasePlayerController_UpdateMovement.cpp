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
};

struct Ctl {
    virtual ~Ctl();
};

struct Obj130 {
    u8 pad0[8];
    s32 f8;
    s32 fc;
};

struct Anim {
    u8 pad0[4];
    s32 f4;
    u8 pad1[2];
    u16 kind;
    u8 pad2[0x130 - 0xc];
    Ctl *ctl;
};

struct Actor {
    u8 pad0[0x1c];
    Anim *f1c;
    u8 pad1[0x78 - 0x20];
    s32 pos[3];
    u8 pad2[0x128 - 0x84];
    u8 f128[8];
    Obj130 *f130;
    Actor *f134;
    u8 pad3[0x1f8 - 0x138];
    u16 done : 1;
    u16 rest : 15;
    u8 pad4[0x1fe - 0x1fa];
    u16 anim;
};

struct Self {
    void *vt;
    Actor *owner;
    u8 pad0[0x28 - 8];
    Actor *f28;
    u8 pad1[0x31 - 0x2c];
    u8 f31;
    u8 f32;
    u8 f33;
};

struct Game {
    s32 flags;
    u8 pad0[0x3c - 4];
    s32 f3c;
    u8 pad1[0x2158 - 0x40];
    u8 f2158;
    u8 pad2[0x2170 - 0x2159];
    Fx32 f2170;
    u8 pad3[0x21d9 - 0x2174];
    u8 f21d9;
    u8 pad4[0x259c - 0x21da];
    Actor *f259c;
    u8 pad5[0x4620 - 0x25a0];
    u8 f4620[0x480c - 0x4620];
    s32 f480c;
};

struct World {
    u8 pad0[0xf4];
    s32 mode;
};

struct Pad {
    u16 f0;
    u16 held;
    u16 f4;
    u16 pressed;
};

extern "C" {
extern Game *gState;
extern World *gWorld;
extern Pad *gPad;

void Player_MoveCameraRelative(Actor *, s32, s32);
void Player_MoveTankStyle(Actor *, s32);
Actor *World_FindNearestActor(World *, Actor *, s32, s32, Fx32, s32, s32);
u8 Fire_GetCount(void *, s32);
s32 State_GetFlag(Game *, s32);
void State_SetFlag(Game *, s32, s32);
void CInteractableNPC_BuildActions(Obj130 *, Actor *);
void CControllerManager_SendMessage(void *, s32, Actor *, s32);
void Actor_PlayAnim(Actor *, s32, s32, s32, s32);
s32 CActor_GetBasicAnim(Actor *, s32);
s32 Random_GetUpTo(s32);
s32 World_GetZoneCount(World *, s32);
s32 World_GetZone(World *, s32, s32);
s32 Zone_Contains(s32, s32 *);

/* Handles the player every frame: movement, running (B, State+0x2158), slowdown until time State+0x3C, nearby
 * actor (+0x28), fires, walk and idle animations. */
void CBasePlayerController_UpdateMovement(Self *self) {
    bool canRun = true;
    bool below  = false;
    if (gState->f480c < gState->f3c) {
        canRun = false;
        below  = true;
    }

    if (self->f31 != 0) {
        Player_MoveCameraRelative(self->owner, canRun, below);
    } else {
        Player_MoveTankStyle(self->owner, 1);
    }
    if (self->owner->f134 != NULL) {
        self->owner->f134->f134 = 0;
        self->owner->f134       = 0;
    }
    self->f28 = World_FindNearestActor(gWorld, self->owner, -1, -1, 0x384000, -1, 1);
    if (Fire_GetCount(gState->f4620, gWorld->mode) != 0) {
        if (World_FindNearestActor(gWorld, self->owner, 0xb, 0x104, 0x64000, -1, 1) != NULL) {
            gState->f2170 = Fx32(-0x1000);
            gState->f21d9 = 1;
        }
    }
    if (gWorld->mode == 6 && State_GetFlag(gState, 0x33) != 0 && State_GetFlag(gState, 0x34) == 0 &&
        Fire_GetCount(gState->f4620, 6) == 0) {
        State_SetFlag(gState, 0x34, 1);
        Actor *npc = gState->f259c;
        if (npc != NULL) {
            Obj130 *npcActions = npc->f130;
            npcActions->f8     = 0;
            npcActions->fc     = 0;
            CInteractableNPC_BuildActions(npcActions, npc);
        }
    }
    if (self->f28 != NULL && self->f32 == 0) {
        CControllerManager_SendMessage(self->f28->f128, 3, self->owner, 2);
    }
    Anim *attached = self->owner->f1c;
    if (attached != NULL && attached->kind != 0x103 && attached->kind != 0xff && attached->kind != 0xfe &&
        attached->kind != 0xfa) {
        attached->f4 |= 0x82;
        if (self->owner->f1c->ctl != NULL) {
            delete self->owner->f1c->ctl;
            self->owner->f1c->ctl = 0;
        }
        self->owner->f1c = 0;
    }
    if (gState->flags & 0x80) {
        return;
    }
    if (gPad->pressed & 2) {
        gState->f2158 = !gState->f2158;
    }
    if (gPad->held & 0xf0) {
        if (below) {
            Actor_PlayAnim(self->owner, 0x6a, 1, 0, 0);
        } else if (gState->f2158 == 0) {
            Actor_PlayAnim(self->owner, CActor_GetBasicAnim(self->owner, 0), 1, 0, 0);
        } else {
            Actor_PlayAnim(self->owner, CActor_GetBasicAnim(self->owner, 5), 1, 0, 0);
        }
        self->f33 = Random_GetUpTo(6) + 6;
        return;
    }
    bool inZone = false;
    s32 n       = World_GetZoneCount(gWorld, 0xd);
    if (n > 0) {
        for (u8 i = 0; i < n; i++) {
            if (Zone_Contains(World_GetZone(gWorld, 0xd, i), self->owner->pos) != 0) {
                Actor_PlayAnim(self->owner, 0xac, 1, 0, 0);
                inZone = true;
                break;
            }
        }
    }
    if (inZone) {
        return;
    }
    if (self->owner->anim != 0 && self->owner->anim != 1) {
        s32 animVariant = 1;
        if (self->owner->anim != 0) {
            self->f33--;
            if (self->f33 == 0) {
                self->f33   = Random_GetUpTo(6) + 6;
                animVariant = 2;
            }
        }
        Actor_PlayAnim(self->owner, CActor_GetBasicAnim(self->owner, animVariant), 1, 0, 0);
    } else if (self->owner->anim == 1 && self->owner->done == 1) {
        Actor_PlayAnim(self->owner, CActor_GetBasicAnim(self->owner, 1), 1, 0, 0);
    }
}
}
