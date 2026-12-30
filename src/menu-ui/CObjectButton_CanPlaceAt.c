/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 size;
    s32 x4;
    s32 y8;
    u16 w;
    u16 h;
    u8 pad10[4];
    u8 n;
    u8 n2;
    u8 pad16[6];
    s32 offs[1];
} Map;

typedef struct Room Room;
typedef struct Item Item;

struct Item {
    u8 pad0[0x108];
    s32 hw;
    s32 hh;
    u8 pad110[0x18];
    Room *room;
    u8 pad12c[4];
    u8 *def;
    u8 pad134[0x18];
    s32 x;
    s32 y;
    u8 pad154[8];
    s32 spot;
};

struct Room {
    u8 pad0[0xc4];
    s32 px;
    s32 py;
    u8 padcc[0x18];
    Item *items[23];
    Map *map;
};

extern GameState *gState;

static inline u8 *Tiles(Map *m) {
    return (u8 *) (m->n * 4) + (s32) &m->offs[0];
}

static inline u8 *Spots(Map *m) {
    return (u8 *) (m->n2 * 8) + (s32) ((u8 *) m->size + (s32) Tiles(m));
}

/* Returns 1 if the furniture fits at cell (x, y) with half sizes w, h: uniform floor, no other furniture, room
 * entrance left free. */
u8 CObjectButton_CanPlaceAt(Item *self, s32 x, s32 y, s32 w, s32 h) {
    s32 i2;
    s32 j2;
    Map *mq;
    Item *other;
    s32 floorTile;
    Map *roomMap;
    s32 otherHeight;
    Room *curRoom;
    s32 i3;
    s32 startY;
    u8 t;
    s32 j1;
    s32 areaHeight;
    u8 *g;
    Map *mp;
    s32 areaWidth;
    s32 i1;
    u8 t2;
    s32 startX;

    curRoom = self->room;
    roomMap = curRoom->map;
    if (x < 0 || y < 0 || x + w >= roomMap->w || y + h >= roomMap->h) {
        return 0;
    }
    floorTile = Tiles(roomMap)[(u32) ((x + 1) + (y + 1) * roomMap->w)];
    if (*(s32 *) (self->def + 0x30) == 0) {
        mp         = curRoom->map;
        startY     = y - 2;
        startX     = x - 2;
        areaWidth  = w * 2 + 4;
        areaHeight = h * 2 + 4;
        if (startX < 0 || startY < 0 || startX + areaWidth >= roomMap->w || startY + areaHeight >= roomMap->h) {
            return 0;
        }
        for (j1 = startY; j1 < startY + areaHeight; j1++) {
            for (i1 = startX; i1 < startX + areaWidth; i1++) {
                t = Tiles(mp)[(u32) (mp->w * j1 + i1)];
                if (t != floorTile || t == 0xff) {
                    return 0;
                }
            }
        }
    } else {
        mq = curRoom->map;
        for (j2 = y; j2 < y + h * 2; j2++) {
            for (i2 = x; i2 < x + w * 2; i2++) {
                t2 = Tiles(mq)[(u32) (i2 + j2 * mq->w)];
                if (t2 != floorTile || t2 == 0xff) {
                    if (self->spot != Spots(mq)[(u32) (i2 + j2 * mq->w)]) {
                        return 0;
                    }
                }
            }
        }
    }
    g = gState->hotel;
    for (i3 = 0; i3 < *(s32 *) (g + *(s32 *) (g + 0x2e0) * 0x58 + 0x54); i3++) {
        other = curRoom->items[i3];
        if (other != self) {
            otherHeight = other->hh * 2;
            if (x < other->x + other->hw * 2 && x + w * 2 > other->x && y < other->y + otherHeight && y + h * 2 > other->y) {
                return 0;
            }
        }
    }
    if (x <= curRoom->px && x + w * 2 >= curRoom->px) {
        if (y <= curRoom->py && y + w * 2 >= curRoom->py) {
            return 0;
        }
    }
    return 1;
}
