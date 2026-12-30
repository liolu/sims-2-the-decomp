/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    s32 Int() const {
        return v >> 12;
    }
};

struct Ent {
    s32 kind;
    u8 pad4;
    u8 cnt;
    u8 pad6[2];
};

struct O {
    u8 pad[0x9e4];
    Ent e[1];
};

struct Item {
    u8 id;
    u8 pad[3];
};

struct Grp {
    Item items[21];
    s32 n;
};

struct Game {
    u8 pad[0x68];
    s32 f68;
    u8 pad6c[0x41f8 - 0x6c];
    Grp grp[1];
};

extern "C" {
s32 Hotel_GetScore(Grp *g);
Fx32 Room_GetScoreRate(s32 kind);
s32 Hotel_FindGuestRoom(s32 kind);
u8 *ObjectDef_GetObject(s32 id);
extern Game *gState;

/* Computes the price of rented room guestSlot: base by type, hotel score and furniture value times the nights; +5
 * % when the aspiration is 0. */
s32 Npc_GetRoomBill(O *npcs, s32 guestSlot) {
    Fx32 scoreRate;
    s32 price;
    u16 basePrice;
    u16 furnitureSum;
    u8 i;
    u16 roomSlot;
    u16 furnitureValue;
    s32 total;

    Hotel_GetScore(gState->grp);
    price = 0;
    switch (npcs->e[guestSlot].kind) {
        case 0x1d:
            price = 400;
            break;
        case 0xf:
            price = 600;
            break;
        case 0x12:
            price = 700;
            break;
        case 8:
            price = 800;
            break;
        case 0x14:
            price = 1000;
            break;
    }
    basePrice    = price;
    scoreRate    = Room_GetScoreRate(npcs->e[guestSlot].kind);
    furnitureSum = 0;
    roomSlot     = Hotel_FindGuestRoom(npcs->e[guestSlot].kind);
    for (i = 0; i < gState->grp[roomSlot].n; i++) {
        furnitureSum += *(s16 *) (ObjectDef_GetObject(gState->grp[roomSlot].items[i].id) + 0xe);
    }
    furnitureValue = (Fx32(furnitureSum << 12) * Fx32(20)).Int();
    total          = basePrice + scoreRate.Int() + furnitureValue * npcs->e[guestSlot].cnt;
    if (gState->f68 != 0) {
        return total;
    }
    return (Fx32(total << 12) * Fx32(0x10cc)).Int();
}
}
