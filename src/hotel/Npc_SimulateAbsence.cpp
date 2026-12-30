/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Stamp {
    s32 t;
};

struct Date {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
};

struct Slot {
    u8 pad[0x10];
    s32 state;
    u32 flags;
    u8 pad18[2];
    u8 type;
    u8 pad1b[5];
    Stamp when;
    void *thing;
    u8 pad28[4];
};

struct Ent {
    s32 kind;
    u8 slot;
    u8 cnt;
    u8 pad6[2];
};

struct News {
    u16 text;
    s32 who;
    u8 day;
};

struct O {
    Slot slots[57];
    u8 pad[0x9e4 - 57 * 0x2c];
    Ent e[5];
    u8 pada0c[0xd0c - 0xa0c];
    News news[8];
};

struct Game {
    u8 pad[0x2f78];
    u8 st;
    u8 pad2f79[0x4530 - 0x2f79];
    u8 o4530[1];
};

extern "C" {
extern Game *gState;
void Dust_CatchUp(void *, const Stamp *);
Date Time_GetDate(const Stamp *);
s32 Random_Chance(s32);
s32 Random_GetRange(s32, s32);
void Npc_RemoveGuest(O *o, s32 idx, s32 pay);

/* Catches up the time spent out of the game between last and now: guest departures and front desk news (at +0xD0C,
 * 12 bytes each, texts 0x9E6 to 0xA0F). A clock set backwards gives text 0x9EF. */
void Npc_SimulateAbsence(O *npcData, const Stamp *last, const Stamp *now) {
    s32 elapsed;
    u8 newsCount;
    u8 firstWeekday;
    u8 extraCount;
    u8 leaveChance;
    u8 lastWeekday;
    u8 i;
    u8 j;

    if (gState->st == 0) {
        return;
    }
    elapsed = now->t - last->t;
    Dust_CatchUp(gState->o4530, now);
    newsCount    = 0;
    firstWeekday = 0;
    extraCount   = 0;
    leaveChance  = 0;
    lastWeekday  = 6;
    if (elapsed < -3660) {
        npcData->news[0].text = 0x9ef;
        npcData->news[0].who  = 0;
        npcData->news[0].day  = 0;
        npcData->news[1].text = 0x9ef;
        npcData->news[1].who  = 1;
        npcData->news[1].day  = 0;
        newsCount += 2;
    } else if (elapsed >= 31536000) {
        npcData->news[0].text = 0x9ee;
        npcData->news[0].who  = 0;
        npcData->news[0].day  = 0;
        newsCount++;
        extraCount = 3;
    } else if (elapsed >= 2592000) {
        npcData->news[0].text = 0x9ed;
        npcData->news[0].who  = 0;
        npcData->news[0].day  = 0;
        newsCount++;
        extraCount  = 3;
        leaveChance = 10;
    } else if (elapsed >= 604800) {
        npcData->news[0].text = 0x9ec;
        npcData->news[0].who  = 0;
        npcData->news[0].day  = 0;
        newsCount++;
        extraCount  = 2;
        leaveChance = 1;
    } else if (elapsed >= 86400) {
        npcData->news[0].text = 0x9eb;
        npcData->news[0].who  = 0;
        npcData->news[0].day  = 0;
        newsCount++;
        extraCount   = 1;
        firstWeekday = Time_GetDate(last).week;
        lastWeekday  = Time_GetDate(now).week;
    }
    for (i = 0; i < 5; i++) {
        if (npcData->e[i].slot != 0x3f &&
            (npcData->slots[npcData->e[i].slot].when.t + 43200 < now->t || Random_Chance(leaveChance) != 0)) {
            if (npcData->slots[npcData->e[i].slot].state == 5) {
                switch (npcData->slots[npcData->e[i].slot].type) {
                    case 1:
                        npcData->news[newsCount].text = 0x9ea;
                        break;
                    case 2:
                        npcData->news[newsCount].text = 0x9e9;
                        break;
                    case 3:
                        npcData->news[newsCount].text = 0x9e8;
                        break;
                    case 4:
                        npcData->news[newsCount].text = 0x9e6;
                        break;
                    case 0:
                    default:
                        npcData->news[newsCount].text = 0x9e7;
                        break;
                }
                npcData->news[newsCount].who = npcData->e[i].slot;
                npcData->news[newsCount].day = Time_GetDate(&npcData->slots[npcData->e[i].slot].when).week;
                newsCount++;
            }
            if (npcData->slots[npcData->e[i].slot].when.t < now->t) {
                Npc_RemoveGuest(npcData, i, 1);
            } else {
                Npc_RemoveGuest(npcData, i, 0);
            }
        }
    }
    for (j = 0; j < extraCount; j++) {
        npcData->news[newsCount].text = Random_GetRange(0x9f1, 0xa0f);
        npcData->news[newsCount].who  = Random_GetRange(2, 0x16);
        if (npcData->news[newsCount].who == 5 && (npcData->slots[5].flags & 1) == 0) {
            npcData->news[newsCount].who = 0x14;
        }
        if (npcData->news[newsCount].who == 0x2d) {
            npcData->news[newsCount].who = 0x14;
        }
        if (firstWeekday < lastWeekday) {
            npcData->news[newsCount].day = Random_GetRange(firstWeekday, lastWeekday);
        } else if (Random_Chance(50) != 0) {
            npcData->news[newsCount].day = Random_GetRange(lastWeekday, 6);
        } else {
            npcData->news[newsCount].day = Random_GetRange(0, firstWeekday);
        }
        newsCount++;
    }
}
}
