/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 pos[4];
    s32 state;
    u8 pad14[0x24 - 0x14];
    s32 thing;
    s32 f28;
} Slot;

typedef struct {
    s32 kind;
    u8 slot;
    u8 pad5[3];
} Ent;

typedef struct {
    u8 p0[0x2c];
    s32 id;
    u16 target;
    u16 f32;
    u8 f34;
    u8 active;
    u8 f36;
    u8 p37[5];
    u16 arg;
    u8 p3e[0x4c - 0x3e];
} Act;

typedef struct {
    Slot slots[57];
    u8 pad[0x9e4 - 57 * 0x2c];
    Ent e[5];
    Act act[10];
    u8 fd04;
    u8 fd05;
    u16 fd06;
    u8 fd08;
} W;

typedef struct {
    u8 id;
    u8 pad[3];
} Item;

typedef struct {
    Item items[21];
    s32 count;
} House;

typedef struct {
    u8 pad0[0x3038];
    u8 f3030[0x4200 - 0x3038];
    House houses[6];
} G;

typedef struct {
    u8 p0[0xf4];
    s32 cur;
} Mgr;

typedef struct {
    u8 p0[0xda8];
    s32 fda8;
} T;

extern G *gState;
extern Mgr *gWorld;
extern T *gGame;

s32 Hotel_FindGuestRoom(s32);
void NpcTask_AddFurnishRoom(u32, s32);
void Phone_ReceiveCall(void *p, s32 a, s32 b, s32 c, void *d, s32 e);
void Screen_PushCurrent(s32);
void CHudDisplay_ShowNotification(s32, s32, s32);
void Screen_PopCurrent(void);

static inline void Zero4(s32 *p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
}

static inline s32 Cur(void) {
    return gWorld->cur;
}

static inline s32 Has(W *w, s32 id) {
    u8 i;
    for (i = 0; i < 10; i++) {
        if (w->act[i].active != 0 && w->act[i].id == id) {
            return 1;
        }
    }
    return 0;
}

static inline Act *Find(W *w, s32 id) {
    u8 i;
    for (i = 0; i < 10; i++) {
        if (w->act[i].active != 0 && w->act[i].id == id) {
            return &w->act[i];
        }
    }
    return 0;
}

/* Checks the rented rooms: without a sofa, bed, toilet, shower, sink or fridge the guest complains (texts 0xA12 to
 * 0xA17); otherwise validates request 0xA19 once the furniture is placed. */
void Npc_UpdateFurnitureDemands(W *npcData) {
    u8 i;

    if (!Has(npcData, 0xa19)) {
        for (i = 0; i < 5; i++) {
            if (npcData->e[i].slot != 0x3f && npcData->slots[npcData->e[i].slot].state == 5 && npcData->e[i].kind != Cur() &&
                npcData->slots[npcData->e[i].slot].thing == 0) {
                s32 hasSofa;
                s32 hasFridge;
                s32 hasBed;
                s32 hasToilet;
                s32 hasShower;
                s32 hasSink;
                s32 textId;
                s32 furnitureId;
                s32 isMissing;
                s32 roomIndex;
                G *save;
                s32 j;
                roomIndex = Hotel_FindGuestRoom(npcData->e[i].kind);
                save      = gState;
                hasSofa   = 0;
                hasFridge = 0;
                hasBed    = 0;
                hasToilet = 0;
                hasShower = 0;
                hasSink   = 0;
                for (j = 0; j < *(s32 *) ((u8 *) save + roomIndex * 0x58 + 0x4254); j++) {
                    u8 id = save->houses[roomIndex].items[j].id;
                    if (id >= 0x80 && id <= 0x8f) {
                        hasSofa = 1;
                    } else if (id >= 0x6a && id <= 0x7f) {
                        hasToilet = 1;
                    } else if (id >= 0xd1 && id <= 0xe8) {
                        hasFridge = 1;
                    } else if (id >= 0xb9 && id <= 0xd0) {
                        hasShower = 1;
                    } else if (id >= 0xe9 && id <= 0xf4) {
                        hasSink = 1;
                    } else if (id >= 0x53 && id <= 0x5b) {
                        hasBed = 1;
                    }
                }
                isMissing   = 0;
                furnitureId = 0x3f;
                textId      = 0;
                if (hasSofa == 0) {
                    isMissing   = 1;
                    furnitureId = 0x80;
                    textId      = 0xa12;
                } else if (hasToilet == 0) {
                    furnitureId = 0x6a;
                    textId      = 0xa14;
                    isMissing   = 1;
                }
                if (hasFridge == 0) {
                    isMissing   = 1;
                    furnitureId = 0xd1;
                    textId      = 0xa17;
                } else if (hasShower == 0) {
                    furnitureId = 0xb9;
                    textId      = 0xa15;
                    isMissing   = 1;
                }
                if (hasSink == 0) {
                    isMissing   = 1;
                    furnitureId = 0xe9;
                    textId      = 0xa16;
                } else if (hasBed == 0) {
                    furnitureId = 0x53;
                    textId      = 0xa13;
                    isMissing   = 1;
                }
                if (isMissing) {
                    s32 callArgs[4];
                    Zero4(callArgs);
                    NpcTask_AddFurnishRoom(npcData->e[i].slot, furnitureId);
                    Phone_ReceiveCall(gState->f3030, npcData->e[i].slot, textId, 0x126, callArgs, 0);
                    npcData->fd08 = 1;
                    return;
                }
            }
        }
    } else {
        s32 j;
        u8 k;
        s32 roomIndex;
        G *save;
        s32 topMenu;
        Act *demand;
        demand = Find(npcData, 0xa19);
        for (k = 0; k < 5; k++) {
            if (demand->target == npcData->e[k].slot) {
                roomIndex = Hotel_FindGuestRoom(npcData->e[k].kind);
                save      = gState;
                for (j = 0; j < *(s32 *) ((u8 *) save + roomIndex * 0x58 + 0x4254); j++) {
                    s32 sameKind = 0;
                    if (save->houses[roomIndex].items[j].id >= 0x80 && save->houses[roomIndex].items[j].id <= 0x8f &&
                        demand->arg >= 0x80 && demand->arg <= 0x8f) {
                        sameKind = 1;
                    } else if (save->houses[roomIndex].items[j].id >= 0x6a && save->houses[roomIndex].items[j].id <= 0x7f &&
                               demand->arg >= 0x6a && demand->arg <= 0x7f) {
                        sameKind = 1;
                    } else if (save->houses[roomIndex].items[j].id >= 0xd1 && save->houses[roomIndex].items[j].id <= 0xe8 &&
                               demand->arg >= 0xd1 && demand->arg <= 0xe8) {
                        sameKind = 1;
                    } else if (save->houses[roomIndex].items[j].id >= 0xb9 && save->houses[roomIndex].items[j].id <= 0xd0 &&
                               demand->arg >= 0xb9 && demand->arg <= 0xd0) {
                        sameKind = 1;
                    } else if (save->houses[roomIndex].items[j].id >= 0xe9 && save->houses[roomIndex].items[j].id <= 0xf4 &&
                               demand->arg >= 0xe9 && demand->arg <= 0xf4) {
                        sameKind = 1;
                    } else if (save->houses[roomIndex].items[j].id >= 0x53 && save->houses[roomIndex].items[j].id <= 0x5b &&
                               demand->arg >= 0x53 && demand->arg <= 0x5b) {
                        sameKind = 1;
                    }
                    if (sameKind) {
                        demand->active = 0;
                        npcData->fd08  = 1;
                        topMenu        = gGame->fda8;
                        Screen_PushCurrent(0);
                        CHudDisplay_ShowNotification(topMenu + 0x24, 0x972, 0x973);
                        Screen_PopCurrent();
                        return;
                    }
                }
            }
        }
    }
}
