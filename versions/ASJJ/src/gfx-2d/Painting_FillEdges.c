/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 cell[0x20][0x30];
    s32 color;
    u8 key;
} G;

/* Flood fill step: spreads value 0 along the four edges of the canvas over cells of the target color; returns 1 if
 * a cell changed. */
s32 Painting_FillEdges(G *canvas) {
    s32 changed = 0;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    for (i = 1; i < 0x20; i++) {
        if (canvas->key == canvas->cell[i][0] && canvas->cell[(u32) (i - 1)][0] == 0) {
            canvas->cell[i][0] = 0;
            changed            = 1;
        }
    }
    for (j = 0x1e; j >= 0; j--) {
        if (canvas->key == canvas->cell[j][0x2f] && canvas->cell[(u32) (j + 1)][0x2f] == 0) {
            canvas->cell[j][0x2f] = 0;
            changed               = 1;
        }
    }
    for (k = 1; k < 0x30; k++) {
        if (canvas->key == canvas->cell[0][k] && canvas->cell[0][(u32) (k - 1)] == 0) {
            canvas->cell[0][k] = 0;
            changed            = 1;
        }
    }
    for (l = 0x2e; l >= 0; l--) {
        if (canvas->key == canvas->cell[0x1f][l] && canvas->cell[0x1f][(u32) (l + 1)] == 0) {
            canvas->cell[0x1f][l] = 0;
            changed               = 1;
        }
    }
    return changed;
}
