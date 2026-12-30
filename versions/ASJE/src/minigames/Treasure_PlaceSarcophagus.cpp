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
};

extern "C" {
s32 Random_GetUpTo(u16 n);

/* Buries the mummy sarcophagus (type 8) in the fixed cell column 5, row 14; called when the player uses the
 * pyramid. */
void Treasure_PlaceSarcophagus(Map *map) {
    Tile *t          = &map->tiles[map->count];
    t->id            = 8;
    t->b9            = Random_GetUpTo(0xff);
    t->pos.x         = Fx32(5 << 12) * Fx32(0x1b333) + Fx32(0x6ccc) + Fx32(Random_GetUpTo(0xfff)) * Fx32(0xd999);
    t->pos.y         = Fx32(14 << 12) * Fx32(0x1b333) + Fx32(0x6ccc) + Fx32(Random_GetUpTo(0xfff)) * Fx32(0xd999);
    map->grid[14][5] = map->count;
    map->count++;
}
}
