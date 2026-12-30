/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
};

static inline Fx32 FromInt(s32 i) {
    return Fx32(i << 12);
}

static inline Fx32 MulRaw(Fx32 a, s32 b) {
    return Fx32((s32) (((s64) a.v * b + 0x800) >> 12));
}

static inline Fx32 AddRaw(Fx32 a, s32 b) {
    return Fx32(a.v + b);
}

static inline s16 ScaleInt(s32 n, Fx32 k) {
    return (s16) ((s32) (((s64) (n << 12) * k.v + 0x800) >> 12) >> 12);
}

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

struct Queue {
    u8 unk_00[8];
    s32 head;
    s32 tail;
};

struct Thing {
    u8 unk_00[0xa];
    u16 id;
    u8 unk_0c[0x128 - 0xc];
    u8 events[8];
    Queue *queue;
};

struct Pref {
    u16 *lines;
    s32 unk_04;
    u8 kind;
    u8 fav;
    u8 any;
    u8 unk_0b[9];
};

struct World {
    u8 unk_00[0xf4];
    s32 mode;
    Thing *player;
};

struct Room {
    u8 unk_000[0x300];
    u8 flags;
    u8 unk_301;
};

struct Odds {
    u16 v[5];
};

struct OwnerInfo {
    u8 language;
    u8 color;
    u8 month;
    u8 day;
    u16 nick[10];
    u16 nickLen;
    u16 comment[26];
    u16 commentLen;
};

struct Scr {
    s32 f0;
    s32 id;
};

struct Engine {
    u8 pad[0xdac];
    Scr *scr;
};

struct Phone {
    u8 active;
};

struct Game {
    u8 pad[0x5b];
    u8 level;
    u8 f5c;
    u8 mood;
    u8 pad5e[0x68 - 0x5e];
    s32 f68;
    u8 pad6c[0x2f60 - 0x6c];
    Money money;
    u8 pad2f70[8];
    u8 st;
    u8 pad2f79[0x3030 - 0x2f79];
    Phone phone;
    u8 pad3031[0x41f8 - 0x3031];
    u8 places[0x47f0 - 0x41f8];
    Date date;
    s32 now;
    const Date *GetClock() const {
        return &date;
    }
};

struct Ent {
    s32 kind;
    u8 slot;
    u8 cnt;
    u8 pad6[2];
};

struct Quest {
    u8 pad[0x2c];
    s32 id;
    u16 who;
    u16 place;
    u8 f34;
    u8 active;
    u8 pad36[0x4c - 0x36];
};

struct O;

extern "C" {
extern Game *gState;
extern World *gWorld;
extern Engine *gGame;
extern const Pref gNpcVoiceSounds[];
extern Room gPaintings[];
extern Odds data_02132724;

void Npc_UpdateQuestTimers(O *);
void Npc_UpdateRoamers(O *);
void Npc_SpawnVisitor(O *);
void Npc_UpdateArrivals(O *);
void Npc_UpdateDepartures(O *);
void Npc_SpawnExtraRobot(O *);
void Npc_ShowAbsenceNews(O *);
void Npc_UpdateFurnitureDemands(O *);
void Npc_SpreadMoods(O *);
void Npc_ChooseDestination(O *, s32);
void Npc_StartGoonRaid(O *);
void Npc_MakeRandomCall(O *, u8);
s32 Npc_PickRandomCaller(O *, s32);
s32 State_GetFlag(Game *, s32);
void State_SetFlag(Game *, s32, s32);
s32 Random_Chance(u32);
s32 Random_GetRange(s32, s32);
u32 Random_GetUpTo(s32);
s32 Hotel_IsRoomBuilt(void *, s32);
s32 Hotel_IsBigfootUpsetRecent(void *);
void Phone_ReceiveCall(Phone *, u16, s32, s32, Args *, Kinds *);
void CControllerManager_SendMessage(void *, s32, s32, s32);
void CInteractableNPC_BuildActions(Queue *, Thing *);
s32 Game_DetectSims2GbaCartridge(s32 *, s32);
void OS_GetOwnerInfo(OwnerInfo *);
}

struct Slot {
    s32 time;
    s32 f4;
    u8 unk_08[8];
    s32 state;
    u8 unk_14[4];
    u16 id;
    u8 mood;
    u8 level;
    s8 score;
    u8 unk_1d[7];
    Thing *thing;
    u8 flags;
    u8 unk_29[3];

    void SetMood(u8 m, s32 notify) {
        u8 old   = mood;
        mood     = m;
        Thing *t = thing;
        if (t == 0) {
            return;
        }
        if (notify == 1 && (mood != 0 || old != 5)) {
            CControllerManager_SendMessage(t->events, 0x5f, mood, 2);
        }
        Queue *q = t->queue;
        if (q == 0) {
            return;
        }
        q->head = 0;
        q->tail = 0;
        CInteractableNPC_BuildActions(t->queue, t);
    }

    s32 LikesPlayer() {
        s32 x = 1;
        u16 k = gWorld->player->id;
        if (k == 0x3a || k == 0x3c) {
            x = 0;
        }
        const Pref *p = &gNpcVoiceSounds[id];
        u8 any        = p->any;
        u8 kind       = p->kind;
        if (x == kind || any == 0xff) {
            return 0;
        }
        return 1;
    }
};

struct O {
    Slot slots[57];
    s32 minute;
    s32 f9d0;
    s32 f9d4;
    s32 f9d8;
    s32 f9dc;
    s32 f9e0;
    Ent e[5];
    Quest quests[10];
    u8 padd04[5];
    u8 fd09;
    u8 fd0a;
    u8 fd0b;
};

/* id of the current screen, 0x32 when there is none */
static inline s32 ScrId(Engine *m) {
    return m->scr != 0 ? m->scr->id : 0x32;
}

static inline const Date *Today() {
    return &gState->date;
}

/* text line of a sim; everybody uses the lines of entry 16 on month 9, day 19 */
static inline s32 Line(const Slot *s, s32 n) {
    const Date *d = Today();
    if (d->month == 9 && (u16) d->day == 0x13) {
        return gNpcVoiceSounds[16].lines[n];
    }
    return gNpcVoiceSounds[s->id].lines[n];
}

static inline s32 PickCaller(O *o) {
    if (Random_Chance(40) != 0) {
        for (u8 i = 0; i < 10; i++) {
            if (o->quests[i].active != 0 && (o->quests[i].id == 0x868 || o->quests[i].id == 0x8b6)) {
                return (u8) o->quests[i].who;
            }
        }
    }
    return Npc_PickRandomCaller(o, 0x3f);
}

static inline s32 HasQuest(O *o, s32 id) {
    for (u8 i = 0; i < 10; i++) {
        if (o->quests[i].active != 0 && o->quests[i].id == id) {
            return 1;
        }
    }
    return 0;
}

static inline void Send(O *o, u16 who, s32 text) {
    Phone_ReceiveCall(&gState->phone, who, text, Line(&o->slots[who], 0), 0, 0);
}

/* Updates all NPCs each frame: quests, arrivals, departures, moods, painting sales and calls every minute,
 * birthday and special day messages, GBA cartridge bonus. */
extern "C" void Npc_UpdateAll(O *table) {
    if (gState->st != 0) {
        Npc_UpdateQuestTimers(table);
        if (ScrId(gGame) != 0x14) {
            Npc_UpdateRoamers(table);
        }
        Npc_SpawnVisitor(table);
        Npc_UpdateArrivals(table);
        Npc_UpdateDepartures(table);
        Npc_SpawnExtraRobot(table);
        Npc_ShowAbsenceNews(table);
        Npc_UpdateFurnitureDemands(table);
    }
    if (State_GetFlag(gState, 0x26) != 0 && table->slots[13].state != 3) {
        table->slots[13].state = 3;
    }
    if (table->minute != gState->GetClock()->minute) {
        table->minute = gState->GetClock()->minute;
        u16 rnd       = Random_GetRange(0, 100);
        s32 done      = 0;
        if (gWorld->mode != 1 && Hotel_IsRoomBuilt(gState->places, 1) != 0) {
            for (u8 i = 0; i < 5; i++) {
                if (gPaintings[i].flags & 1) {
                    u8 chance = 0;
                    s16 price = 0;
                    switch (gPaintings[i].flags >> 3) {
                        case 0:
                            chance = 5;
                            price  = Random_GetRange(25, 50);
                            break;
                        case 1:
                            chance = 20;
                            price  = Random_GetRange(100, 150);
                            break;
                        case 2:
                            chance = 30;
                            price  = Random_GetRange(150, 300);
                            break;
                        case 3:
                            chance = 20;
                            price  = Random_GetRange(300, 600);
                            break;
                        case 4:
                            chance = 5;
                            price  = Random_GetRange(750, 1500);
                            break;
                    }
                    u8 level = gState->level;
                    chance += level * 5;
                    price = ScaleInt(price, AddRaw(MulRaw(FromInt(level), 0xcc), 0x1000));
                    if (Random_GetRange(0, 1000) <= chance) {
                        gPaintings[i].flags = 0;
                        gPaintings[i].flags |= 2;
                        done    = 1;
                        s32 who = Npc_PickRandomCaller(table, 0x3f);
                        Slot *s = &table->slots[who];
                        u8 mood = s->mood;
                        if (mood > 4) {
                            mood = 0;
                        }
                        s32 line = Line(s, mood + 4);
                        Args a;
                        Kinds k;
                        a.a = 0;
                        a.b = 0;
                        a.c = price;
                        a.d = 0;
                        k.a = 1;
                        k.b = 1;
                        k.c = 1;
                        k.d = 1;
                        gState->money.Add(price);
                        Phone_ReceiveCall(&gState->phone, who, mood + 0x90c, line, &a, &k);
                    }
                }
            }
        }
        if (done == 0) {
            u8 guestCount = 0;
            for (u8 i = 0; i < 5; i++) {
                if (table->e[i].slot != 0x3f && table->slots[table->e[i].slot].state == 5) {
                    guestCount++;
                }
            }
            if (rnd < table->f9d0 + table->f9d8 * guestCount) {
                s32 who = PickCaller(table);
                if (who != 0x3f && gState->st != 0) {
                    Npc_MakeRandomCall(table, who);
                }
            } else if (Random_Chance((u16) table->f9d4) != 0 && Hotel_IsRoomBuilt(gState->places, 0x15) != 0) {
                if (HasQuest(table, 0x90b) == 0) {
                    Npc_StartGoonRaid(table);
                }
            }
        }
    }
    Npc_SpreadMoods(table);
    for (s32 i = 0; i < 57; i++) {
        Slot *s = &table->slots[i];
        if (s->f4 == 0x21) {
            Npc_ChooseDestination(table, i);
        }
        if ((s->flags & 1) == 0 && gState->now >= s->time && Random_GetUpTo(10000) < 1 &&
            (s->state == 3 || s->state == 5 || s->state == 10)) {
            Odds moodOdds = data_02132724;
            if (gState->f68 == 1) {
                moodOdds.v[2] += 200;
            }
            moodOdds.v[2] += gState->mood * 10;
            if (gNpcVoiceSounds[i].fav != 7) {
                moodOdds.v[gNpcVoiceSounds[i].fav] += 100;
            }
            const Date *d = Today();
            if (d->month == 2 && (u16) d->day == 17) {
                moodOdds.v[0] += 50;
                moodOdds.v[1] -= 50;
                moodOdds.v[3] -= 50;
            } else if (d->month == 6 && (u16) d->day == 8) {
                if (s->score > 0) {
                    moodOdds.v[0] += 50;
                    moodOdds.v[2] += 50;
                    moodOdds.v[1] -= 50;
                    moodOdds.v[3] -= 50;
                } else {
                    moodOdds.v[0] -= 50;
                    moodOdds.v[2] -= 50;
                    moodOdds.v[1] += 50;
                    moodOdds.v[3] += 50;
                }
            } else if (d->month == 2 && (u16) d->day == 14) {
                moodOdds.v[2] += 200;
            } else if (d->month == 3 && (u16) d->day == 17) {
                moodOdds.v[4] += 200;
            }
            if (s->LikesPlayer() == 0) {
                moodOdds.v[2] = 0;
            }
            s32 total = 0;
            for (s32 j = 0; j < 5; j++) {
                total += moodOdds.v[j];
            }
            s32 r = Random_GetRange(0, total - 1);
            s32 k = 0;
            r -= moodOdds.v[0];
            while (r >= 0) {
                k++;
                r -= moodOdds.v[k];
            }
            if (k != s->mood && (i != 5 || Hotel_IsBigfootUpsetRecent(gState->places) == 0)) {
                s->SetMood(k, 1);
                s->time = gState->now + 60;
            }
        }
        if (gState->st != 0) {
            if (State_GetFlag(gState, 0x37) == 0 && table->fd0b == 0) {
                s32 scratch;
                table->fd0b = 1;
                scratch     = 0;
                if (Game_DetectSims2GbaCartridge(&scratch, 0) != 0) {
                    Send(table, 0x2d, 0x72a);
                    State_SetFlag(gState, 0x37, 1);
                }
            }
            OwnerInfo ownerInfo;
            OS_GetOwnerInfo(&ownerInfo);
            if (table->fd09 == 0) {
                const Date *d = Today();
                if (ownerInfo.month == d->month && ownerInfo.day == d->day) {
                    Phone_ReceiveCall(&gState->phone, 0x10, 0x713, 0x217, 0, 0);
                    table->fd09 = 1;
                }
            }
            if (table->fd0a == 0) {
                const Date *d = Today();
                if (d->month == 9 && (u16) d->day == 19) {
                    Phone_ReceiveCall(&gState->phone, 0x10, 0x714, 0x217, 0, 0);
                    table->fd0a = 1;
                } else if (d->month == 12 && (u16) d->day == 14) {
                    if (gWorld->mode != 4 && State_GetFlag(gState, 0x37) == 0) {
                        Send(table, 0x2d, 0x715);
                        table->fd0a = 1;
                        State_SetFlag(gState, 0x37, 1);
                    }
                } else if (d->month == 10 && (u16) d->day == 9) {
                    Send(table, 0x10, 0x716);
                    table->fd0a = 1;
                } else if (d->month == 1 && (u16) d->day == 4) {
                    Send(table, 0x17, 0x717);
                    table->fd0a = 1;
                } else if (d->month == 2 && (u16) d->day == 17) {
                    Send(table, 0x14, 0x718);
                    table->fd0a = 1;
                } else if (d->month == 3 && (u16) d->day == 14) {
                    Send(table, 9, 0x719);
                    table->fd0a = 1;
                } else if (d->month == 1 && (u16) d->day == 28) {
                    if (Hotel_IsRoomBuilt(gState->places, 0x1c) != 0) {
                        Send(table, 5, 0x71a);
                        table->fd0a = 1;
                    }
                } else if (d->month == 8 && (u16) d->day == 7) {
                    Send(table, 0x15, 0x71b);
                    table->fd0a = 1;
                } else if (d->month == 3 && (u16) d->day == 15) {
                    Send(table, 0xf, 0x71c);
                    table->fd0a = 1;
                } else if (d->month == 6 && (u16) d->day == 8) {
                    Send(table, 0x14, 0x71d);
                    table->fd0a = 1;
                } else if (d->month == 7 && (u16) d->day == 22) {
                    Send(table, 9, 0x71e);
                    table->fd0a = 1;
                } else if (d->month == 7 && (u16) d->day == 23) {
                    Send(table, 0x15, 0x71f);
                    table->fd0a = 1;
                } else if (d->month == 9 && (u16) d->day == 6) {
                    Send(table, 10, 0x720);
                    table->fd0a = 1;
                } else if (d->month == 10 && (u16) d->day == 16) {
                    Send(table, 0x2d, 0x721);
                    table->fd0a = 1;
                } else if (d->month == 10 && (u16) d->day == 31) {
                    Send(table, 8, 0x722);
                    table->fd0a = 1;
                } else if (d->month == 2 && (u16) d->day == 14) {
                    Send(table, 0x15, 0x723);
                    table->fd0a = 1;
                } else if (d->month == 3 && (u16) d->day == 17) {
                    Send(table, 0x14, 0x724);
                    table->fd0a = 1;
                } else if (d->month == 3 && (u16) d->day == 21) {
                    Send(table, 9, 0x725);
                    table->fd0a = 1;
                } else if (d->month == 4 && (u16) d->day == 7) {
                    Send(table, 0x15, 0x726);
                    table->fd0a = 1;
                } else if (d->month == 4 && (u16) d->day == 21) {
                    Send(table, 10, 0x727);
                    table->fd0a = 1;
                } else if (d->month == 4 && (u16) d->day == 22) {
                    Send(table, 0x2d, 0x728);
                    table->fd0a = 1;
                } else if (d->month == 5 && (u16) d->day == 14) {
                    Send(table, 7, 0x729);
                    table->fd0a = 1;
                }
            }
        }
    }
}
