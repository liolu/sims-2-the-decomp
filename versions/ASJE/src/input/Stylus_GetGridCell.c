/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

typedef struct {
    s16 x, y;
} Pt;

typedef struct {
    s16 x, y;
    s16 w, h;
    s16 cw, ch;
    s16 nx, ny;
} Grid;

static inline void CP_SetDiv32_32(u32 numer, u32 denom) {
    *(volatile u16 *) 0x04000280 = 0;
    *(volatile u32 *) 0x04000290 = numer;
    *(volatile u64 *) 0x04000298 = denom;
}

static inline void CP_WaitDiv(void) {
    while (*(volatile u16 *) 0x04000280 & 0x8000) {
    }
}

static inline s32 CP_GetDivResult32(void) {
    return *(volatile s32 *) 0x040002A0;
}

static inline s32 CP_GetDivRemainder32(void) {
    return *(volatile s32 *) 0x040002A8;
}

static inline s32 Div(s32 a, s32 b) {
    CP_SetDiv32_32(a, b);
    CP_WaitDiv();
    return CP_GetDivResult32();
}

static inline s32 Mod(s32 a, s32 b) {
    CP_SetDiv32_32(a, b);
    CP_WaitDiv();
    return CP_GetDivRemainder32();
}

/* Converts point p to a column and row of grid grid, written into cell; returns 0 and -1 outside the cells. */
s32 Stylus_GetGridCell(void *stylus, Pt p, Grid *grid, Pt *cell) {
    s16 delta;
    s16 remainder;

    delta     = p.x - grid->x;
    cell->x   = Div(delta, grid->cw);
    remainder = Mod(delta, grid->cw);
    if (remainder < 0 || remainder >= grid->w || cell->x >= grid->nx) {
        cell->x = -1;
    }
    delta     = p.y - grid->y;
    cell->y   = Div(delta, grid->ch);
    remainder = Mod(delta, grid->ch);
    if (remainder < 0 || remainder >= grid->h || cell->y >= grid->ny) {
        cell->y = -1;
    }
    if (cell->x >= 0 && cell->y >= 0) {
        return 1;
    }
    cell->x = -1;
    cell->y = -1;
    return 0;
}
