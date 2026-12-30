/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 bg;
    u16 tile;
    u16 palette;
} FrameTiles;

extern int gScreen;
extern FrameTiles data_0213e570[];

extern void Bg_FillMapRect(s32 bg, s32 x, s32 y, s32 w, s32 h, u16 entry);

/* Draws a window frame of w x h cells at (x, y) with nine consecutive tiles: corners, edges and center. */
void Menu_DrawWindowFrame(u8 x, u8 y, u8 w, u8 h) {
    u8 right;
    u8 bottom;

    Bg_FillMapRect(data_0213e570[gScreen].bg, x, y, 1, 1,
                   data_0213e570[gScreen].tile | (data_0213e570[gScreen].palette << 12));
    Bg_FillMapRect(data_0213e570[gScreen].bg, x + 1, y, w - 2, 1,
                   (data_0213e570[gScreen].tile + 1) | (data_0213e570[gScreen].palette << 12));
    right = x + w - 1;
    Bg_FillMapRect(data_0213e570[gScreen].bg, right, y, 1, 1,
                   (data_0213e570[gScreen].tile + 2) | (data_0213e570[gScreen].palette << 12));
    Bg_FillMapRect(data_0213e570[gScreen].bg, x, y + 1, 1, h - 2,
                   (data_0213e570[gScreen].tile + 3) | (data_0213e570[gScreen].palette << 12));
    Bg_FillMapRect(data_0213e570[gScreen].bg, right, y + 1, 1, h - 2,
                   (data_0213e570[gScreen].tile + 5) | (data_0213e570[gScreen].palette << 12));
    bottom = y + h - 1;
    Bg_FillMapRect(data_0213e570[gScreen].bg, x, bottom, 1, 1,
                   (data_0213e570[gScreen].tile + 6) | (data_0213e570[gScreen].palette << 12));
    Bg_FillMapRect(data_0213e570[gScreen].bg, x + 1, bottom, w - 2, 1,
                   (data_0213e570[gScreen].tile + 7) | (data_0213e570[gScreen].palette << 12));
    Bg_FillMapRect(data_0213e570[gScreen].bg, right, bottom, 1, 1,
                   (data_0213e570[gScreen].tile + 8) | (data_0213e570[gScreen].palette << 12));
    Bg_FillMapRect(data_0213e570[gScreen].bg, x + 1, y + 1, w - 2, h - 2,
                   (data_0213e570[gScreen].tile + 4) | (data_0213e570[gScreen].palette << 12));
}
