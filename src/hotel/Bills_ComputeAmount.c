/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct Item {
    u8 id;
    u8 p[3];
} Item;
typedef struct Grp {
    Item it[21];
    s32 count;
} Grp;
typedef struct W {
    u8 pad0[0x5c];
    u8 k;
    u8 pad1[0x41f8 - 0x5d];
    Grp g[6];
} W;

extern W *gState;
s32 Hotel_IsRoomBuilt(void *, s32);
u16 *Hotel_GetRoomInfo(s32);
s16 *ObjectDef_GetObject(s32);

/* Computes the bill: value of the built rooms / 10 plus furniture prices / 200, minus 5 % per business point. */
s32 Bills_ComputeAmount(void) {
    s32 total = 0;
    s32 furnitureValue;
    s32 i, k, j;
    for (i = 0; i < 33; i++) {
        if (Hotel_IsRoomBuilt(((GameState *) gState)->hotel, i) != 0) {
            total += *Hotel_GetRoomInfo(i);
        }
    }
    total /= 10;
    furnitureValue = 0;
    for (k = 0; k < 6; k++) {
        for (j = 0; j < gState->g[k].count; j++) {
            furnitureValue += ObjectDef_GetObject(gState->g[k].it[j].id)[7];
        }
    }
    furnitureValue /= 200;
    total += furnitureValue;
    return total - (total * (gState->k * 5)) / 100;
}
