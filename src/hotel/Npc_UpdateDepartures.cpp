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
extern s32 data_0212888c[];
s32 FX_ModS32(s32, s32);
}

static inline s32 DateToDays(s32 year, s32 month, s32 day) {
    s32 adj;
    year -= 2000;
    day += year * 365 + (year >> 2);
    day += data_0212888c[(u32) (month - 1)];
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
    u8 pad[0x9e4 - 57 * 0x2c];
    Ent e[5];
};

struct Game {
    u8 pad[0x47f0];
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

u32 World_CountNpcs(Mgr *);
Thing *World_CreateNpc(Mgr *, s32);
void CFadeControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, void *);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);
void Npc_PlaceAtSpawnPoint(Thing *, s32, s32);
void World_PlaceOnGround(Mgr *, Thing *);
void Npc_RemoveGuest(O *o, s32 idx, s32 pay);

/* When a guest's stay is over, sends them to pay at the front desk (state 2, room 0x0D) until 6 pm; if not checked
 * out in time, they leave on their own and pay. */
void Npc_UpdateDepartures(O *npcData) {
    u8 i;

    for (i = 0; i < 5; i++) {
        if (npcData->e[i].slot == 0x3f) {
            continue;
        }
        const Date *today = &gState->date;
        Stamp now;
        now.Set(today);
        now.SetTime(today->hour, today->minute, today->second);
        if (now.t < npcData->slots[npcData->e[i].slot].time.t) {
            continue;
        }
        if (npcData->slots[npcData->e[i].slot].state == 5) {
            s32 roomId;
            npcData->slots[npcData->e[i].slot].state = 2;
            npcData->slots[npcData->e[i].slot].room  = 0xd;
            npcData->slots[npcData->e[i].slot].time.Set(&gState->date);
            npcData->slots[npcData->e[i].slot].time.SetTime(18, 0, 0);
            roomId = gWorld->cur;
            if (roomId == 0xd && npcData->slots[npcData->e[i].slot].thing == 0 &&
                World_CountNpcs(gWorld) < gRoomMaxNpcs[roomId]) {
                Thing *guest = World_CreateNpc(gWorld, npcData->slots[npcData->e[i].slot].id);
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
                Npc_PlaceAtSpawnPoint(guest, 0, -1);
                World_PlaceOnGround(gWorld, guest);
            }
        } else {
            Npc_RemoveGuest(npcData, i, 1);
        }
    }
}
}
