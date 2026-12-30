/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 cell[0x20][0x30];
    s32 color;
} G;

s32 FX_Div(s32, s32);

static inline s32 Abs(s32 x) {
    return x < 0 ? -x : x;
}

/* Draws a one-cell-wide line from (x, y) to (x1, y1) with the color at +0x600 of canvas canvas. */
void Painting_DrawLine(G *canvas, s32 x, s32 y, s32 x1, s32 y1) {
    s32 sx;
    s32 dy;
    s32 n;
    s32 dx;
    s32 sy;
    s32 fx;
    s32 fy;
    s32 i;

    dx = (s16) (x1 - x);
    dy = (s16) (y1 - y);
    n  = Abs(dx);
    if (Abs(dy) > n) {
        n = Abs(dy);
    }
    if (n <= 0) {
        return;
    }
    sx = FX_Div(dx << 12, n << 12);
    sy = FX_Div(dy << 12, n << 12);
    fx = x << 12;
    fy = y << 12;
    for (i = 0; i <= n; i++) {
        canvas->cell[y][x] = canvas->color;
        fx += sx;
        fy += sy;
        y = (fy + 0x800) >> 12;
        x = (fx + 0x800) >> 12;
    }
}
