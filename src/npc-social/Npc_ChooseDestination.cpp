/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Ent {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    u16 f18;
    u8 p1a[0xa];
    s32 f24;
    s32 f28;
};

struct Visit {
    s32 kind;
    u8 slot;
    u8 cnt;
    u8 pad6[2];
};

struct O {
    Ent e[57];
    u8 pad[0x9e4 - 57 * 0x2c];
    Visit v[5];
};

struct Clock {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
    u32 hour;
};

struct Mgr {
    u8 pad[0xf0];
    u8 on;
    u8 padf1[3];
    s32 cur;
};

struct Sched {
    s8 from;
    s8 to;
    u8 pad2[2];
    s32 home;
    u8 pad8[0xc];
};

extern "C" {
extern u8 *gState;
extern Sched data_02132908[];
extern Mgr *gWorld;
extern u8 gRoomIsPublic[];
extern s32 data_02120198[];
s32 Random_Chance(s32);
s32 Random_GetRange(s32, s32);
s32 Hotel_IsRoomBuilt(u8 *, s32);

static inline u32 Hour(const Clock *c) {
    return c->hour;
}

/* Chooses the next room (+4) of NPC npcId from its state: guest in the bedroom at the scheduled hours, else a
 * random built public room; +8 forces a room, 0x21 = none. */
void Npc_ChooseDestination(O *table, s32 npcId) {
    u8 visitIndex;

    if (table->e[npcId].f8 == 0x21) {
        if (Random_Chance(1)) {
            if (table->e[npcId].f10 == 5) {
                if (Random_Chance(25) || (Hour((Clock *) ((s32) gState + 0x47f0)) >= data_02132908[npcId].from &&
                                          Hour((Clock *) ((s32) gState + 0x47f0)) <= data_02132908[npcId].to)) {
                    for (visitIndex = 0; visitIndex < 5; visitIndex++) {
                        if (npcId == table->v[visitIndex].slot) {
                            table->e[npcId].f4 = table->v[visitIndex].kind;
                            break;
                        }
                    }
                } else {
                    s32 dest           = Random_GetRange(0, 32);
                    table->e[npcId].f4 = dest;
                    if (Random_Chance(15)) {
                        s32 home = data_02132908[npcId].home;
                        if (Hotel_IsRoomBuilt(gState + 0x41f8, home)) {
                            table->e[npcId].f4 = home;
                        }
                    } else if (Random_Chance(2)) {
                        if (gWorld->on && Hotel_IsRoomBuilt(gState + 0x41f8, gWorld->cur) && gRoomIsPublic[gWorld->cur]) {
                            table->e[npcId].f4 = gWorld->cur;
                        }
                    } else if (Random_Chance(25)) {
                        table->e[npcId].f4 = data_02120198[Random_GetRange(0, 5)];
                    }
                    while (Hotel_IsRoomBuilt(gState + 0x41f8, table->e[npcId].f4) == 0 ||
                           gRoomIsPublic[table->e[npcId].f4] == 0) {
                        table->e[npcId].f4 = Random_GetRange(0, 32);
                    }
                }
            } else if (table->e[npcId].f10 == 3) {
                s32 dest           = Random_GetRange(0, 32);
                table->e[npcId].f4 = dest;
                if (Random_Chance(15)) {
                    s32 home = data_02132908[npcId].home;
                    if (Hotel_IsRoomBuilt(gState + 0x41f8, home)) {
                        table->e[npcId].f4 = home;
                    }
                } else if (Random_Chance(30)) {
                    if (gWorld->on && Hotel_IsRoomBuilt(gState + 0x41f8, gWorld->cur) && gRoomIsPublic[gWorld->cur]) {
                        table->e[npcId].f4 = gWorld->cur;
                    }
                }
                while (Hotel_IsRoomBuilt(gState + 0x41f8, table->e[npcId].f4) == 0 || gRoomIsPublic[table->e[npcId].f4] == 0) {
                    table->e[npcId].f4 = Random_GetRange(0, 32);
                }
            } else if (table->e[npcId].f10 == 10) {
                s32 n       = Random_GetRange(0, 5);
                Ent *record = (Ent *) table + (u32) npcId;
                record->f4  = data_02120198[n];
                if (Hotel_IsRoomBuilt(gState + 0x41f8, table->e[(u32) npcId].f4) == 0) {
                    do {
                        table->e[npcId].f4 = data_02120198[Random_GetRange(0, 5)];
                    } while (Hotel_IsRoomBuilt(gState + 0x41f8, table->e[npcId].f4) == 0);
                }
            }
        }
    } else {
        table->e[npcId].f4 = table->e[npcId].f8;
        table->e[npcId].f8 = 0x21;
    }
    if (npcId == 13) {
        Ent *record = &table->e[npcId];
        if (record->f4 == 13) {
            record->f4 = 7;
        }
    }
}
}
