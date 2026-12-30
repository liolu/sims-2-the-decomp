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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}

    void Copy(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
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

extern "C" {
extern s32 data_02128750[];
s32 FX_ModS32(s32, s32);
}

static inline s32 DateToDays(s32 year, s32 month, s32 day) {
    s32 adj;
    year -= 2000;
    day += year * 365 + (year >> 2);
    day += data_02128750[(u32) (month - 1)];
    if ((year & 3) != 0 || month > 2) {
        adj = 1;
    } else {
        adj = 0;
    }
    return day + adj;
}

struct Stamp {
    s32 t;
    void Set(const Date *date) {
        t = (DateToDays(date->year + 2000, date->month, date->day) - 1) * 86400 + 0x80000000;
    }
    void Trunc() {
        if (t < 0) {
            t -= FX_ModS32(t + 0x80000000, 86400);
        } else {
            t -= FX_ModS32(t, 86400);
        }
    }
    void Add(s32 d) {
        t += d;
    }
    void SetTime(s32 h, s32 m, s32 s) {
        Trunc();
        t += m * 60 + h * 3600 + s;
    }
};

struct Thing {
    u8 pad[0x78];
    Vec3 pos;
    u8 pad84[0xdc - 0x84];
    u8 dirty;
};

struct Slot {
    s32 f0;
    s32 room;
    s32 f8;
    s32 fc;
    s32 state;
    s32 f14;
    u16 id;
    u8 pad1a[6];
    Stamp time;
    Thing *thing;
    s32 f28;
};

struct Ent {
    s32 kind;
    u8 slot;
    u8 cnt;
    u8 pad6[2];
};

struct O {
    Slot slots[57];
    u8 pad[0x9e0 - 57 * 0x2c];
    s32 next;
    Ent e[5];
};

struct Sched {
    s8 from;
    s8 to;
    u8 pad2[0x12];
};

struct Game {
    u8 pad[0x41f8];
    u8 grp[0x47f0 - 0x41f8];
    Date date;
};

struct Mgr {
    u8 pad[0xf4];
    s32 cur;
};

struct MsgA {
    u8 base[0x1c];
    s32 f1c;
    u8 f20;
    u8 p21[3];
};

extern "C" {
extern Game *gState;
extern Mgr *gWorld;
extern u8 gRoomMaxNpcs[];
extern s32 gFxZero;
extern Sched data_021327d4[];

s32 Random_GetRange(s32, s32);
s32 Random_Chance(s32);
s32 Hotel_GetScore(void *);
u32 World_CountNpcs(Mgr *);
Thing *World_CreateNpc(Mgr *, s32);
void CFadeControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, void *);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);
void Npc_PlaceAtSpawnPoint(Thing *, s32, s32);
void World_PlaceOnGround(Mgr *, Thing *);

/* Makes a guest arrive at the front desk (room 0x0D, state 1) if there is a free slot and fewer than two are
 * waiting; they wait 8 hours. Follows +0x9E0 and the hotel score required by the NPC. */
void Npc_UpdateArrivals(O *npcData) {
    u8 roll         = Random_GetRange(0, 100);
    u8 waitingCount = 0;
    u8 i;
    u16 npcId;
    s16 tries;
    s32 forced;
    u8 k;
    u8 hotelScore;

    for (i = 0; i < 5; i++) {
        if (npcData->e[i].slot != 0x3f && npcData->slots[npcData->e[i].slot].state == 1) {
            waitingCount++;
        }
    }
    if (waitingCount >= 2) {
        return;
    }
    if (roll >= 20) {
        return;
    }
    npcId  = Random_GetRange(0, 0x38);
    tries  = 30;
    forced = 0;
    if (npcData->next != 0x3f) {
        npcId  = npcData->next;
        forced = 1;
        if (npcData->slots[npcId].state != 0) {
            forced = 0;
        } else {
            npcData->next = 0x3f;
        }
    }
    while (npcData->slots[npcId].state != 0) {
        npcId = Random_GetRange(0, 0x38);
        tries--;
        if (tries <= 0) {
            return;
        }
    }
    hotelScore = Hotel_GetScore(gState->grp);
    if ((hotelScore < data_021327d4[npcId].from || hotelScore > data_021327d4[npcId].to) && Random_Chance(75) && !forced) {
        return;
    }
    for (k = 0; k < 5; k++) {
        if (npcData->e[k].slot == 0x3f) {
            s32 roomId;
            const Date *today;
            npcData->slots[npcId].time.Set(&gState->date);
            today = &gState->date;
            npcData->slots[npcId].time.SetTime(today->hour, today->minute, today->second);
            npcData->slots[npcId].time.Add(0x7080);
            npcData->slots[npcId].state = 1;
            npcData->slots[npcId].room  = 0xd;
            npcData->e[k].kind          = 0x21;
            npcData->e[k].slot          = npcId;
            roomId                      = gWorld->cur;
            if (roomId == 0xd && npcData->slots[npcData->e[k].slot].thing == 0 &&
                World_CountNpcs(gWorld) < gRoomMaxNpcs[roomId]) {
                Thing *guest = World_CreateNpc(gWorld, npcData->slots[npcData->e[k].slot].id);
                Vec3 spawnPos;
                if (guest != 0) {
                    MsgA fadeParams;
                    CFadeControllerParams_Ctor(&fadeParams);
                    fadeParams.f1c = 0x1e;
                    fadeParams.f20 = 1;
                    Actor_PushController(guest, 0x46, &fadeParams, 0);
                    Actor_PlayAnim(guest, 0, 1, 1, 0);
                    ControllerParams_Dtor(&fadeParams);
                }
                spawnPos.x.v = gFxZero;
                spawnPos.y.v = 0x199;
                spawnPos.z.v = gFxZero;
                if (spawnPos != guest->pos) {
                    guest->pos.Copy(spawnPos);
                    guest->dirty = 1;
                }
                Npc_PlaceAtSpawnPoint(guest, 0, 0);
                World_PlaceOnGround(gWorld, guest);
            }
            return;
        }
    }
}
}
