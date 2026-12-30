/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct S {
    u8 pad0[0xa0c];
    u16 arr[0x300];
    s32 count;
    s32 f1010;
} S;

extern GameState *gState;
s32 Random_GetUpTo(u16 n);
void Treasure_PlaceItem(S *s, s32 a, s32 b);
s32 State_GetFlag(u8 *p, s32 id);
void Treasure_PlaceSarcophagus(S *s);
s32 Npc_HasQuest(u8 *p, s32 a, s32 b);

/* Shuffles the cells then buries 148 random objects; adds the sarcophagus if flag 0x21 is set, and the treasure
 * chest if quest 0x859 is active. */
void Treasure_Scatter(S *map) {
    s32 i;
    s32 j;
    u16 tmp;

    for (i = 0; i < map->count; i++) {
        j           = i + Random_GetUpTo((u16) (map->count - i - 1));
        tmp         = map->arr[i];
        map->arr[i] = map->arr[j];
        map->arr[j] = tmp;
    }
    map->f1010 = 0;
    for (i = 0; i < 0x94; i++) {
        Treasure_PlaceItem(map, i, -1);
    }
    if (State_GetFlag(((u8 *) gState), 0x21) != 0) {
        Treasure_PlaceSarcophagus(map);
    }
    if (Npc_HasQuest(gState->npcs, 0x859, -1) != 0) {
        Treasure_PlaceItem(map, 0x95, 6);
    }
}
