/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 f0;
    u8 pad1[8];
    s8 f9;
    s8 fa;
    u8 pad2[0x2d - 0xb];
    u8 f2d;
} S;

extern S *gArcadeMaze;
extern u8 gArcadeMazeMaps[][4][4][8][8];
extern u16 data_02126668[];
extern u16 data_02126648[];
extern u16 data_02126608[];
void ArcadeMaze_DrawSprite16(u8, u8, u16 *, u8);

/* Draws the 64 cells of the current room: walls, key (cell 3, if not yet taken) and exit door (cell 4, once the
 * key is taken). */
void ArcadeMaze_DrawRoom(void) {
    u8 i;
    u8 j;
    u8 cell;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            cell = gArcadeMazeMaps[gArcadeMaze->f0][gArcadeMaze->fa][gArcadeMaze->f9][j][i];
            if (cell != 2 && cell != 3 && cell != 4) {
                ArcadeMaze_DrawSprite16(i << 4, j << 4, data_02126648, cell);
            } else if (cell == 3 && gArcadeMaze->f2d == 0) {
                ArcadeMaze_DrawSprite16(i << 4, j << 4, data_02126668, 2);
            } else if (cell == 4 && gArcadeMaze->f2d != 0) {
                ArcadeMaze_DrawSprite16(i << 4, j << 4, data_02126608, 2);
            }
        }
    }
}
