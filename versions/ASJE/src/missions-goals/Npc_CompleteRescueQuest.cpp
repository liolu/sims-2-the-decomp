/* compiler: 1.2/sp2p3 */
#include "m2c.h"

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

struct Brain {
    u8 pad[8];
    s32 n;
    s32 cur;
};

struct Thing {
    u8 pad[0x130];
    Brain *brain;
};

struct Slot {
    u8 pad[0x1a];
    u8 state;
    u8 level;
    s8 score;
    u8 pad1d[7];
    Thing *thing;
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
    s32 player;
};

static inline s32 Mode(const World *w) {
    return w->mode;
}

struct Game {
    u8 pad[0x68];
    s32 f68;
    u8 pad6c[0x2f60 - 0x6c];
    Money money;
};

struct Engine {
    u8 pad[0xda8];
    u8 *cur;
};

struct Blk {
    s32 w[8];
};

struct MsgS {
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

struct Msg {
    union {
        MsgS s;
        s32 w[2];
    };
};

extern "C" {
extern Game *gState;
extern World *gWorld;
extern Engine *gGame;
extern s32 gScreen;
extern s32 gFriendshipThresholds[];
void *CNPCControllerParams_Ctor(Blk *);
void Actor_PlayAnim(Thing *, s32, s32, s32, s32);
void Actor_AddController(Thing *, s32, Blk *, s32);
void ControllerParams_Dtor(Blk *);
void Screen_PushCurrent(s32);
void CHudDisplay_ShowNotification(u8 *, s32, s32);
void CInteractableNPC_BuildActions(Brain *, Thing *);
void Actor_FaceActor(s32, Thing *, s32);
void Game_OpenMenu(Engine *, s32, s32, s32, s32, s32);
void Screen_PopCurrent(void);

static inline void Swap(void) {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

static inline void SetState(Slot *s, u8 state) {
    Thing *t;
    Brain *b;

    s->state = state;
    t        = s->thing;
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

static inline void SendMsg(s32 pl, u8 e, u16 id) {
    Msg m;
    m.s.e  = e;
    m.s.f0 = 0;
    m.s.d  = 0x58;
    m.s.f1 = 0;
    m.s.f2 = 1;
    m.s.a  = id;
    m.s.b  = 0;
    m.s.c  = 0;
    Game_OpenMenu(gGame, 0xe, 1, pl, m.w[0], m.w[1]);
}

/* Completes a rescue (type 2) in the current room: NPC lost in the desert (0x8B8) or locked in the freezer
 * (0x868); reward of 150, friendship +5, thanks. */
void Npc_CompleteRescueQuest(O *npcList) {
    u8 i;

    for (i = 0; i < 10; i++) {
        if (npcList->quests[i].active != 0 && npcList->quests[i].state == 2 && npcList->quests[i].place == Mode(gWorld)) {
            Blk params;
            Thing *npcActor;
            u8 *hud;
            u8 *banner;

            npcList->quests[i].active = 0;
            npcList->dirty            = 1;
            Swap();
            npcActor = npcList->slots[npcList->quests[i].who].thing;
            CNPCControllerParams_Ctor(&params);
            if (npcActor != 0) {
                Actor_PlayAnim(npcActor, 0, 0, 1, 0);
                Actor_AddController(npcActor, 5, &params, 0);
            }
            Swap();
            hud = gGame->cur;
            Screen_PushCurrent(0);
            banner = hud + 0x24;
            SetState(&npcList->slots[npcList->quests[i].who], 5);
            AddScore(&npcList->slots[npcList->quests[i].who], 5);
            Actor_FaceActor(gWorld->player, npcActor, 0);
            if (npcList->quests[i].id == 0x8b8) {
                gState->money.Add(150);
                CHudDisplay_ShowNotification(banner, 0x969, 0x973);
                SendMsg(gWorld->player, npcList->quests[i].who, 0x933);
            } else if (npcList->quests[i].id == 0x868) {
                gState->money.Add(150);
                CHudDisplay_ShowNotification(banner, 0x96a, 0x973);
                SendMsg(gWorld->player, npcList->quests[i].who, 0x928);
            }
            Screen_PopCurrent();
            ControllerParams_Dtor(&params);
            return;
        }
    }
}
}
