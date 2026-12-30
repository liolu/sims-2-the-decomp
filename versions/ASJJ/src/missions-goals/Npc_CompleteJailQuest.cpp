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

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
};

struct Brain {
    u8 pad[8];
    s32 n;
    s32 cur;
};

struct Sim {
    u8 pad0[0xa];
    u16 id;
    u8 padc[0x130 - 0xc];
    Brain *brain;
};

struct Slot {
    u8 pad[0x1a];
    u8 state;
    u8 level;
    s8 score;
    u8 pad1d[7];
    Sim *sim;
    u8 pad28[4];
};

struct Quest {
    u8 pad[0x2c];
    s32 id;
    u16 who;
    u16 place;
    u8 pad34;
    u8 active;
    u8 pad36[2];
    s32 state;
    u16 timer;
    u8 pad3e[0x4c - 0x3e];
};

struct O {
    Slot slots[57];
    u8 pad[0xa0c - 57 * 0x2c];
    Quest quests[10];
    u8 padd04[4];
    u8 dirty;
};

struct World {
    u8 pad[0xf4];
    s32 mode;
    Sim *sim;
};

static inline s32 Mode(const World *w) {
    return w->mode;
}

struct Game {
    u32 flags;
    u8 pad4[0x70 - 4];
    s32 f68;
};

struct Engine {
    u8 pad[0xda8];
    u8 *cur;
};

struct MsgStop {
    u8 base[0x10];
    u8 rest[0x1c - 0x10];
};

struct MsgAnim {
    u8 base[0x20];
    Sim *target;
    u8 pad24[0x30 - 0x24];
    u16 anim;
    u8 pad32[5];
    u8 b37;
    u8 rest[0x3c - 0x38];
};

struct MsgMove {
    u8 base[0x10];
    Vec3 pos;
    Sim *target;
    u8 pad20[4];
    Fx32 speed;
    u8 pad28[0x31 - 0x28];
    u8 b31;
    u8 rest[0x34 - 0x32];
};

struct TextS {
    u16 a;
    u8 b;
    u8 c;
    u16 d;
    u8 e;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 5;
};

struct Text {
    union {
        TextS s;
        s32 w[2];
    };
};

struct MsgSend {
    u8 base[0x10];
    s32 kind;
    s32 f14;
    Sim *target;
    s32 w0;
    s32 w1;
    u8 rest[0x38 - 0x24];
};

struct MsgFace {
    u8 base[0x28];
    Sim *from;
    Sim *to;
};

extern "C" {
extern Game *gState;
extern World *gWorld;
extern Engine *gGame;
extern s32 gScreen;
extern s32 gFriendshipThresholds[];
void *CNPCControllerParams_Ctor(MsgStop *);
void Actor_PlayAnim(Sim *, s32, s32, s32, s32);
void Actor_AddController(Sim *, s32, void *, s32);
void Actor_PushController(Sim *, s32, void *, s32);
Sim *World_FindActor(World *, s32, s32);
void CAnimationControllerParams_Ctor(MsgAnim *);
void CWaypointControllerParams_Ctor(MsgMove *);
void CMenuSwitchControllerParams_Ctor(MsgSend *);
void CGradualLookAtControllerParams_Ctor(MsgFace *);
void ControllerParams_Dtor(void *);
void Screen_PushCurrent(s32);
void CHudDisplay_ShowNotification(u8 *, s32, s32);
void CInteractableNPC_BuildActions(Brain *, Sim *);
void Screen_PopCurrent(void);

static inline void Swap(void) {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

static inline void SetState(Slot *s, u8 state) {
    Sim *t;
    Brain *b;

    s->state = state;
    t        = s->sim;
    if (t == 0) {
        return;
    }
    b = t->brain;
    if (b == 0) {
        return;
    }
    b->n   = 0;
    b->cur = 0;
    CInteractableNPC_BuildActions(t->brain, t);
}

static inline void AddScore(Slot *s, s32 n) {
    s32 v;
    u8 *p;

    v = s->score + n;
    if (gState->f68 == 2) {
        v += 1;
    }
    if (v < -100) {
        v = -100;
    } else if (v > 100) {
        v = 100;
    }
    s->score = v;
    p        = &s->level;
    *p       = 0;
    while (s->level < 6 && s->score > gFriendshipThresholds[s->level]) {
        *p = *p + 1;
    }
}

static inline void SetText(MsgSend *msg, Sim *t, u16 id) {
    Text m;
    m.s.a   = id;
    m.s.b   = 0;
    m.s.c   = 0;
    msg->w0 = m.w[0];
    m.s.e   = t->id;
    m.s.d   = 0x58;
    m.s.f0  = 0;
    m.s.f1  = 0;
    m.s.f2  = 1;
    msg->w1 = m.w[1];
}

/* Completes the jail quest (type 4) in the current room: the NPC says thanks, leaves through the door, text 0x968,
 * friendship +5 and mood 5. */
void Npc_CompleteJailQuest(O *npcList) {
    u8 i;

    for (i = 0; i < 10; i++) {
        if (npcList->quests[i].active != 0 && npcList->quests[i].state == 4 && npcList->quests[i].place == Mode(gWorld)) {
            MsgStop stop;
            MsgAnim anim;
            MsgMove move;
            MsgSend send;
            MsgFace face;
            Sim *npcActor;
            Sim *door;
            u8 *hud;

            npcList->quests[i].active = 0;
            npcList->dirty            = 1;
            Swap();
            npcActor = npcList->slots[npcList->quests[i].who].sim;
            CNPCControllerParams_Ctor(&stop);
            if (npcActor != 0) {
                Actor_PlayAnim(npcActor, 0, 0, 1, 0);
                Actor_AddController(npcActor, 5, &stop, 0);
            }
            door = World_FindActor(gWorld, 0xb, 1);
            CAnimationControllerParams_Ctor(&anim);
            CWaypointControllerParams_Ctor(&move);
            CMenuSwitchControllerParams_Ctor(&send);
            send.kind = 0xe;
            SetText(&send, npcActor, 0x927);
            send.target = gWorld->sim;
            send.f14    = 1;
            Actor_PushController(npcActor, 0x37, &send, 0);
            CGradualLookAtControllerParams_Ctor(&face);
            face.from = npcActor;
            face.to   = gWorld->sim;
            Actor_PushController(npcActor, 0x10, &face, 0);
            anim.target = door;
            anim.anim   = 0x87;
            anim.b37    = 1;
            Actor_PushController(npcActor, 3, &anim, 0);
            move.target = gWorld->sim;
            move.speed  = Fx32(0x8000);
            Actor_PushController(npcActor, 0x1b, &move, 0);
            Actor_PushController(npcActor, 3, &anim, 0);
            move.target = 0;
            move.speed  = Fx32(0x1000);
            move.b31    = 1;
            move.pos    = Vec3(-0x4000, 0x1000, -0x11000);
            Actor_PushController(npcActor, 0x1b, &move, 0);
            move.pos = Vec3(-0x2000, 0x1000, -0x11000);
            Actor_PushController(npcActor, 0x1b, &move, 0);
            gState->flags |= 0x80;
            anim.b37 = 0;
            Actor_PushController(npcActor, 3, &anim, 0);
            Actor_PlayAnim(gWorld->sim, 0, 0, 1, 0);
            Swap();
            hud = gGame->cur;
            Screen_PushCurrent(0);
            CHudDisplay_ShowNotification(hud + 0x24, 0x968, 0x973);
            SetState(&npcList->slots[npcList->quests[i].who], 5);
            AddScore(&npcList->slots[npcList->quests[i].who], 5);
            Screen_PopCurrent();
            ControllerParams_Dtor(&face);
            ControllerParams_Dtor(&send);
            ControllerParams_Dtor(&move);
            ControllerParams_Dtor(&anim);
            ControllerParams_Dtor(&stop);
            return;
        }
    }
}
}
