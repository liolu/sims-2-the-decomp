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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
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
    u16 kind;
    u8 unk_0e[0x78 - 0xe];
    Vec3 pos;
    u8 unk_84[0x128 - 0x84];
    u8 events[8];
    Queue *queue;
};

struct Node {
    Thing *thing;
    Node *next;
};

struct List {
    u8 unk_00[0x34];
};

struct Pref {
    u8 unk_00[8];
    u8 kind;
    u8 unk_09;
    u8 any;
    u8 unk_0b[9];
};

struct World {
    u8 unk_00[0xf8];
    Thing *player;
};

extern "C" {
Node *CListManager_GetHead(void *);
s32 Hotel_IsBigfootUpsetRecent(void *);
void CControllerManager_SendMessage(void *, s32, s32, s32);
void CInteractableNPC_BuildActions(Queue *, Thing *);
Fx32 Vec3_LengthSq(const Vec3 &);
s32 Random_GetUpTo(s32);
extern s32 gScreen;
extern List gActorLists[];
extern Pref gNpcVoiceSounds[];
extern World *gWorld;
}

struct Ent {
    s32 time;
    u8 unk_04[0xc];
    s32 state;
    u8 unk_14[4];
    u16 type;
    u8 mood;
    u8 unk_1b[9];
    Thing *thing;
    u8 flags;
    u8 unk_29[3];

    /* inlined copy of Npc_GetGiftRequest */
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
        Pref *p = &gNpcVoiceSounds[type];
        u8 any  = p->any;
        u8 kind = p->kind;
        if (x == kind || any == 0xff) {
            return 0;
        }
        return 1;
    }
};

struct Town {
    Ent ents[57];
};

struct G {
    u8 unk_00[0x21dc];
    Town town;
    u8 unk_2ba8[0x41f8 - 0x2ba8];
    u8 phase[0x480c - 0x41f8];
    s32 now;
};

extern "C" {
extern G *gState;

/* Makes moods contagious: an NPC within 4 units may take the neighbour's mood; all switch to mood 5 near a Bigfoot
 * fed less than a day ago. */
void Npc_SpreadMoods(Town *table) {
    Thing *nearby[24];
    s32 n            = 0;
    s32 bigfootUpset = 0;
    s32 now          = gState->now;
    Node *node;

    for (node = CListManager_GetHead(&gActorLists[gScreen]); node != 0; node = node->next) {
        Thing *actor = node->thing;
        if (actor->kind == 2) {
            u16 id = actor->id;
            if (id < 0x18) {
                nearby[n++] = actor;
                if (id == 5 && Hotel_IsBigfootUpsetRecent(gState->phase) != 0) {
                    bigfootUpset = 1;
                }
            }
        }
    }
    for (s32 i = 0; i < n; i++) {
        Thing *actor = nearby[i];
        if (actor->id == 5 && Hotel_IsBigfootUpsetRecent(gState->phase) != 0) {
            continue;
        }
        Ent *record = &gState->town.ents[actor->id];
        if (record->flags & 1) {
            continue;
        }
        if (now < record->time) {
            continue;
        }
        if (record->state != 3 && record->state != 5 && record->state != 10) {
            continue;
        }
        if (bigfootUpset) {
            record->SetMood(5, 1);
            record->time = now + 0x3c;
        } else {
            for (s32 j = 0; j < n; j++) {
                if (j != i) {
                    u8 mood = table->ents[nearby[j]->id].mood;
                    if (mood == 5 || (mood == 2 && !record->LikesPlayer())) {
                        mood = 0;
                    }
                    if (record->mood != mood) {
                        if (Vec3_LengthSq(nearby[(u32) i]->pos - nearby[j]->pos) < Fx32(0x10000)) {
                            if (Random_GetUpTo(0x1c2) == 0) {
                                record->SetMood(mood, 1);
                                record->time = now + 0x3c;
                            }
                        }
                    }
                }
            }
        }
    }
}
}
