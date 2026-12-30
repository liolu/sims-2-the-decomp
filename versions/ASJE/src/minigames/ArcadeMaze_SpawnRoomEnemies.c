/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 a;
    s8 x;
    u8 y;
    u8 b;
    u8 c;
    u8 used;
} Ent;

typedef struct {
    u8 f0;
    u8 pad1[8];
    s8 f9;
    s8 fa;
    u8 pad2[0x30 - 0xb];
    Ent e[10];
} S;

extern S *gArcadeMaze;
extern u8 gArcadeMazeMaps[][4][4][8][8];
s32 Random_GetRange(s32, s32);

/* Clears the 10 enemies, then creates one per cell of value 2 in the current 8x8 room of gArcadeMazeMaps. */
void ArcadeMaze_SpawnRoomEnemies(void) {
    u8 i;
    u8 enemyCount;
    u8 j;

    for (i = 0; i < 10; i++) {
        gArcadeMaze->e[i].used = 0;
    }
    enemyCount = 0;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            if (gArcadeMazeMaps[gArcadeMaze->f0][gArcadeMaze->fa][gArcadeMaze->f9][j][i] == 2 && enemyCount < 10) {
                gArcadeMaze->e[enemyCount].used = 1;
                gArcadeMaze->e[enemyCount].x    = i << 4;
                gArcadeMaze->e[enemyCount].y    = j << 4;
                gArcadeMaze->e[enemyCount].b    = 1;
                gArcadeMaze->e[enemyCount].a    = Random_GetRange(0, 1);
                gArcadeMaze->e[enemyCount].c    = 1;
                enemyCount++;
            }
        }
    }
}
