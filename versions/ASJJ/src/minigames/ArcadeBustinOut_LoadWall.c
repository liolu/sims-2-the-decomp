/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x, y, c, on;
} Cell;
extern Cell (*gArcadeBustinOut)[4];
extern u8 gBustinOutWalls[][4][8];
s32 Random_GetRange(s32, s32);

/* Bustin' Out: fills the 8x4 brick grid with one of the 6 walls of gBustinOutWalls, picked at random; a cell value
 * is its colour. */
void ArcadeBustinOut_LoadWall(void) {
    u8 r = Random_GetRange(0, 5);
    u8 i, j;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            if (gBustinOutWalls[r][j][i] != 0) {
                gArcadeBustinOut[i][j].x  = i << 4;
                gArcadeBustinOut[i][j].y  = j * 8 + 0x20;
                gArcadeBustinOut[i][j].c  = gBustinOutWalls[r][j][i];
                gArcadeBustinOut[i][j].on = 1;
            } else {
                gArcadeBustinOut[i][j].on = 0;
            }
        }
    }
}
