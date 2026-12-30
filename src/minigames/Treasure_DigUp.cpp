/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern "C" {
s32 FX_Div(s32, s32);
void Pocket_AddItem(void *, s32);
u8 *ObjectDef_GetObject(s32);
void Npc_CompleteQuestById(s32, s32, s32);
void State_SetFlag(u8 *, s32, s32);
extern u8 *gState;
extern s32 data_021251c0[];
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
};

struct Pos {
    Fx32 x, y, z;
};

struct Item {
    s32 a, b;
    u8 type;
    u8 pad[3];
};

struct Board {
    s32 count;
    Item items[150];
    u8 grid[24][32];
};

struct Stats {
    u8 pad0[0xc];
    u8 a;
    u8 pad1[2];
    u8 b;
    u8 pad2[0x68 - 0x10];
    s32 money;
    u8 pad3[0x2144 - 0x6c];
    s32 n;
};

/* Digs up the object under position pos: into a pocket if there is room, or into a collection counter (nuclear
 * rods, ship parts), adds its value to the earnings and empties the cell. */
extern "C" s32 Treasure_DigUp(Board *map, Pos pos) {
    s32 row = (pos.y / Fx32(0x1b333)).v >> 12;
    s32 col = (pos.x / Fx32(0x1b333)).v >> 12;
    u8 idx;
    u8 type;
    s32 added;
    Stats *stats;
    u8 *cell;
    s32 itemId;

    if (row < 0 || row >= 24 || col < 0 || col >= 32) {
        return 0;
    }
    cell = &map->grid[row][col];
    idx  = *cell;
    if (idx == 0xff) {
        return 0;
    }
    type  = map->items[idx].type;
    stats = (Stats *) ((GameState *) gState)->player;
    added = 0;
    switch (type) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
            if (stats->n < 6) {
                itemId = data_021251c0[type];
                added  = 1;
                Pocket_AddItem(stats, itemId);
                stats->money += *(s16 *) (ObjectDef_GetObject(itemId) + 0xe);
                if (type == 6) {
                    Npc_CompleteQuestById((s32) (((GameState *) gState)->npcs), 0x859, -1);
                }
            }
            break;
        case 1:
            if (stats->a < 250) {
                stats->a++;
                added = 1;
                stats->money += 40;
            }
            break;
        case 5:
            if (stats->b < 250) {
                stats->b++;
                added = 1;
                stats->money += 150;
            }
            break;
        case 8:
            if (stats->n < 6) {
                added = 1;
                Pocket_AddItem(stats, data_021251c0[type]);
                State_SetFlag(gState, 0x21, 0);
                State_SetFlag(gState, 0x22, added);
            }
            break;
    }
    if (added != 0) {
        *cell = 0xff;
        map->count--;
    }
    return added;
}
