/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Vec3 {
    s32 x, y, z;
};

struct Date {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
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
    void Add(s32 d) {
        t += d;
    }
};

struct Thing {
    u8 pad[0xa];
    u16 id;
    u8 padc[0x128 - 0xc];
    u8 f128[8];
};

struct Slot {
    u8 pad[8];
    s32 f8;
    s32 fc;
    s32 state;
    u8 pad14[0xc];
    Stamp time;
    Thing *thing;
    u8 pad28[4];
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
    u8 pad[0x12];
    u8 f12;
    u8 pad13[0x84 - 0x13];
    s32 f84;
    u8 pad88[0x2f60 - 0x88];
    Money money;
    u8 pad2f70[0x41f8 - 0x2f70];
    u8 f41f8[0x47f0 - 0x41f8];
    Date date;
};

struct Spot {
    u8 pad[0x19];
    u8 dir;
    u8 f1a;
};

extern "C" {
extern Game *gState;
extern s32 gWorld;
extern u8 gRoomIsPublic[];
extern s32 gScreen;
s32 Random_GetRange(s32, s32);
s32 World_GetZoneCount(s32, s32);
Spot *World_GetZone(s32, s32, u8);
void Zone_GetRandomPoint(Spot *, Vec3 *);
s32 Hotel_IsRoomBuilt(void *, s32);
void CControllerManager_SendMessage(void *, s32, Vec3 *, s32);

static inline void Swap(void) {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

/* Puts waiting NPC npcId in room roomId: state 5, stay of 1 to 3 nights, guest count State+0x84 incremented, then
 * they walk to an exit. */
void Npc_CheckIn(O *npcs, s32 npcId, s32 roomId) {
    u8 i;

    if (npcs->slots[npcId].state != 1) {
        return;
    }
    for (i = 0; i < 5; i++) {
        if (npcId == npcs->e[i].slot) {
            u8 nights;
            Thing *guest;
            npcs->e[i].kind = roomId;
            npcs->slots[npcId].time.Set(&gState->date);
            npcs->slots[npcId].time.Trunc();
            npcs->slots[npcId].time.Add(0x7080);
            nights = Random_GetRange(1, 3);
            npcs->slots[npcId].time.Add(nights * 86400);
            npcs->e[i].cnt           = nights;
            npcs->slots[npcId].state = 5;
            gState->f84++;
            Swap();
            if (gState->f12 == 3) {
                gState->money.Add(50);
            }
            guest = npcs->slots[npcs->e[i].slot].thing;
            if (guest != 0) {
                Vec3 v;
                s32 cnt = World_GetZoneCount(gWorld, 0x12);
                v.x     = -0x1000;
                v.y     = 0;
                v.z     = 0x2d000;
                if (cnt > 0) {
                    Spot *exitZone;
                    u8 last = cnt - 1;
                    do {
                        exitZone = World_GetZone(gWorld, 0x12, Random_GetRange(0, last));
                        Zone_GetRandomPoint(exitZone, &v);
                    } while (Hotel_IsRoomBuilt(gState->f41f8, exitZone->dir) == 0 || gRoomIsPublic[exitZone->dir] == 0);
                    npcs->slots[guest->id].f8 = exitZone->dir;
                    npcs->slots[guest->id].fc = exitZone->f1a;
                }
                CControllerManager_SendMessage(guest->f128, 0x1f, &v, 2);
            }
            Swap();
            return;
        }
    }
}
}
