/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk020a3b4c {
    u8 unk0[0xA0C];
    u16 cells[0x300];
    s32 count;
} Unk020a3b4c;

extern u8 gTreasureZones[24][32];

/* Builds the list (+0xA0C) of ground cells where an object can be buried, from the 32x24 zone map gTreasureZones;
 * count at +0x100C. */
void Treasure_CollectCells(Unk020a3b4c *map) {
    s32 y, x;
    map->count = 0;
    for (y = 0; y < 24; y++) {
        for (x = 0; x < 32; x++) {
            if (gTreasureZones[y][x]) {
                map->cells[map->count++] = x + y * 32;
            }
        }
    }
}
