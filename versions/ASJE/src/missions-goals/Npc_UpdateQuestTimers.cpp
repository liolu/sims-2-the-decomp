/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Args {
    s32 a, b, c, d;
};

struct Kinds {
    u8 a, b, c, d;
};

struct Date {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
    s32 hour;
    s32 minute;
    s32 second;
};

extern "C" s32 FX_ModS32(s32, s32);

struct Stamp {
    s32 t;
    void Trunc() {
        if (t < 0) {
            t -= FX_ModS32(t + 0x80000000, 86400);
        } else {
            t -= FX_ModS32(t, 86400);
        }
    }
    void SetTime(s32 h, s32 m, s32 s) {
        Trunc();
        t += m * 60 + h * 3600 + s;
    }
};

struct Msg {
    Stamp time;
    Args args;
    Kinds kinds;
    s32 text;
    u16 sim;
    u8 used;
    u8 seen;
    s32 icon;
};

struct Phone {
    u8 active;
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

struct Ent {
    s32 kind;
    u8 slot;
    u8 cnt;
    u8 pad6[2];
};

struct Quest {
    Stamp time;
    Stamp next;
    u8 pad8[0x18];
    s32 text;
    u16 sim;
    u8 pad26[2];
    s32 icon;
    s32 id;
    u16 who;
    u16 place;
    u8 f34;
    u8 active;
    u8 f36;
    u8 pad37;
    s32 state;
    u16 timer;
    u8 pad3e[0x4c - 0x3e];
};

struct O {
    Slot slots[57];
    u8 pad[0x9e4 - 57 * 0x2c];
    Ent e[5];
    Quest quests[10];
    u8 padd04[4];
    u8 dirty;
};

struct World {
    u8 pad[0xf4];
    s32 mode;
};

struct Count {
    s32 v;
    void Clamp() {
        if (v > 1) {
            v = 1;
        }
    }
};

struct Game {
    u8 pad[0x68];
    s32 f68;
    u8 pad6c[0x3030 - 0x6c];
    Phone phone;
    u8 pad3031[0x44c0 - 0x3031];
    Count count;
    u8 pad44c4[0x47f0 - 0x44c4];
    Date date;
    s32 now;
};

struct Engine {
    u8 pad[0xda8];
    u8 *cur;
};

static inline s32 Mode(const World *w) {
    return w->mode;
}

extern "C" {
extern Game *gState;
extern World *gWorld;
extern Engine *gGame;
extern s32 gFriendshipThresholds[];
s32 Random_Chance(s32);
void CInteractableNPC_BuildActions(Brain *, Thing *);
void Npc_RemoveGuest(O *, s32, s32);
void Phone_ReceiveCall(Phone *, u16, s32, s32, Args *, Kinds *);
void Phone_AddMessage(Phone *, Msg *);
void Screen_PushCurrent(s32);
void CHudDisplay_ShowNotification(u8 *, s32, s32);
void Screen_PopCurrent(void);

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

static inline void Drop(O *o, u8 id, s32 pay) {
    u8 i;
    for (i = 0; i < 5; i++) {
        if (id == o->e[i].slot) {
            Npc_RemoveGuest(o, i, pay);
            return;
        }
    }
}

static inline void Init(Msg *m) {
    m->time.t  = 0x80000000;
    m->text    = 0;
    m->sim     = 0;
    m->used    = 1;
    m->seen    = 0;
    m->icon    = 0x47;
    m->args.a  = 0;
    m->args.b  = 0;
    m->args.c  = 0;
    m->args.d  = 0;
    m->kinds.b = 0;
    m->kinds.a = 0;
    m->kinds.c = 0;
    m->kinds.d = 0;
}

/* Expires the quests whose deadline +0 has passed: failure messages 0x964 to 0x972, one chance in two of
 * friendship -2 and anger; an unhandled 0x90B attack grows every 10 minutes (maximum 4). */
void Npc_UpdateQuestTimers(O *npcList) {
    u8 i;

    for (i = 0; i < 10; i++) {
        if (npcList->quests[i].active == 0) {
            continue;
        }
        if (npcList->quests[i].f36 != 0) {
            s32 now = gState->now;
            if (npcList->quests[i].time.t > now) {
                continue;
            }
            npcList->quests[i].active = 0;
            npcList->dirty            = 1;
            if (Random_Chance(50) != 0) {
                AddScore(&npcList->slots[npcList->quests[i].who], -2);
                SetState(&npcList->slots[npcList->quests[i].who], 1);
            }
            if (npcList->quests[i].state == 9) {
                Drop(npcList, npcList->quests[i].who, 0);
            }
            if (now - npcList->quests[i].time.t < 60) {
                Args a;
                Kinds k;
                u8 *c;
                u8 *p;
                a.a = 0;
                a.b = 0;
                a.c = 0;
                a.d = 0;
                k.a = 0;
                k.b = 1;
                k.c = 1;
                k.d = 1;
                Phone_ReceiveCall(&gState->phone, npcList->quests[i].sim, npcList->quests[i].text, npcList->quests[i].icon, &a,
                                  &k);
                c = gGame->cur;
                Screen_PushCurrent(0);
                p = c + 0x24;
                switch ((u32) npcList->quests[i].id) {
                    case 0x85a:
                        CHudDisplay_ShowNotification(p, 0x964, 0x974);
                        break;
                    case 0x867:
                        CHudDisplay_ShowNotification(p, 0x96c, 0x974);
                        break;
                    case 0x863:
                        CHudDisplay_ShowNotification(p, 0x96d, 0x974);
                        break;
                    case 0x87c:
                        CHudDisplay_ShowNotification(p, 0x967, 0x974);
                        break;
                    case 0x89c:
                        CHudDisplay_ShowNotification(p, 0x968, 0x974);
                        break;
                    case 0x8b8:
                        CHudDisplay_ShowNotification(p, 0x969, 0x974);
                        break;
                    case 0x868:
                        CHudDisplay_ShowNotification(p, 0x96a, 0x974);
                        break;
                    case 0x86c:
                        CHudDisplay_ShowNotification(p, 0x96b, 0x974);
                        break;
                    case 0x86d:
                        CHudDisplay_ShowNotification(p, 0x96e, 0x974);
                        break;
                    case 0x870:
                        CHudDisplay_ShowNotification(p, 0x96f, 0x974);
                        break;
                    case 0x871:
                        CHudDisplay_ShowNotification(p, 0x970, 0x974);
                        break;
                    case 0x90b:
                        if (npcList->quests[i].who == 0x1c) {
                            gState->count.Clamp();
                        }
                        CHudDisplay_ShowNotification(p, 0x971, 0x974);
                        break;
                    case 0xa19:
                        CHudDisplay_ShowNotification(p, 0x972, 0x974);
                        break;
                }
                Screen_PopCurrent();
            } else {
                Msg m;
                Init(&m);
                m.text = npcList->quests[i].text;
                m.time = npcList->quests[i].time;
                m.sim  = npcList->quests[i].sim;
                m.icon = npcList->quests[i].icon;
                Phone_AddMessage(&gState->phone, &m);
            }
        } else {
            s32 now = gState->now;
            if (npcList->quests[i].id == 0x90b && npcList->quests[i].next.t <= now &&
                npcList->quests[i].place != Mode(gWorld)) {
                const Date *d = &gState->date;
                npcList->quests[i].next.SetTime(d->hour, d->minute + 10, d->second);
                npcList->quests[i].timer++;
                if (npcList->quests[i].timer >= 4) {
                    npcList->quests[i].timer = 4;
                }
            }
            if (npcList->quests[i].time.t <= now) {
                npcList->quests[i].active = 0;
                npcList->dirty            = 1;
            }
        }
    }
}
}
