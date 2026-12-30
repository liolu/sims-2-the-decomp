/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 *map;
    u8 pad_04[0x70];
} BgLayer;

typedef struct {
    BgLayer bg[4];
    u8 pad_1d0[8];
} BgEngine;

extern s32 gScreen;
extern BgEngine data_0213944c[];

/* Draws on layer layer a frame of nine consecutive tiles starting at tile tile, palette pal, at (x, y), size w x
 * h. */
void Bg_DrawTileFrame(s32 layer, u16 tile, s32 pal, s32 x, s32 y, u32 w, u32 h) {
    u32 j;
    u16 *cell;
    u32 i;
    u16 entry;
    u32 k;
    u32 n;

    cell = data_0213944c[gScreen].bg[layer].map;
    cell += y * 32;
    *(u16 *) ((u8 *) cell + x * 2) = tile | (pal << 12);
    entry                          = tile | (pal << 12);
    cell += x;
    for (i = 0; i < w - 2; i++) {
        cell[i + 1] = entry + 1;
    }
    n           = w - 2;
    cell[n + 1] = entry + 2;
    cell += 32;
    for (j = 0; j < h - 2; j++) {
        cell[0] = entry + 3;
        for (k = 0; k < w - 2; k++) {
            cell[k + 1] = entry + 4;
        }
        *(u16 *) ((n << 1) + (u32) cell + 2) = entry + 5;
        cell += 32;
    }
    cell[0] = entry + 6;
    for (i = 0; i < w - 2; i++) {
        cell[i + 1] = entry + 7;
    }
    n           = w - 2;
    cell[n + 1] = entry + 8;
}
