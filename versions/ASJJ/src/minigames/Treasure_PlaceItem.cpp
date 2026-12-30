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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
};

struct Tile {
    Vec2 pos;
    u8 id;
    u8 b9;
    u8 pad[2];
};

struct Map {
    s32 count;
    Tile tiles[150];
    u8 grid[24][32];
    u16 cells[770];
    s32 next;
};

struct Entry {
    u16 w[10];
    s32 total;
};

extern "C" {
s32 Random_GetUpTo(u16 n);
extern u8 gTreasureZones[][32];
extern Entry gTreasureItems[];

/* Buries object number itemIndex in the next cell of the list; itemType = type, or -1 to draw it using the zone
 * weights (table gTreasureItems). */
void Treasure_PlaceItem(Map *map, s32 itemIndex, s32 itemType) {
    s32 col;
    s32 row;
    Tile *tile;
    s32 cell = map->cells[map->next++];
    tile     = &map->tiles[itemIndex];
    row      = cell >> 5;
    col      = cell & 0x1f;
    if (itemType == -1) {
        Entry *weights = &gTreasureItems[gTreasureZones[row][col]];
        s32 r          = Random_GetUpTo(weights->total - 1);
        s32 sum        = 0;
        s32 j;
        tile->id = 0;
        for (j = 0; j < 9; j++) {
            sum += weights->w[j];
            if (r < sum) {
                tile->id = j;
                break;
            }
        }
    } else {
        tile->id = itemType;
    }
    tile->b9            = Random_GetUpTo(0xff);
    tile->pos.x         = Fx32(col << 12) * Fx32(0x1b333) + Fx32(0x6ccc) + Fx32(Random_GetUpTo(0xfff)) * Fx32(0xd999);
    tile->pos.y         = Fx32(row << 12) * Fx32(0x1b333) + Fx32(0x6ccc) + Fx32(Random_GetUpTo(0xfff)) * Fx32(0xd999);
    map->grid[row][col] = itemIndex;
    map->count++;
}
}
