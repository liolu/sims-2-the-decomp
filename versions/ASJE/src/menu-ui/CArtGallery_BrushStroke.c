/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 p0[0x44];
    u8 *f44;
    u8 b48[0x650 - 0x48];
    u8 b650[0x20][0x30];
    s32 fc50;
    u8 fc54, fc55, fc56;
    u8 p4;
    s32 fc58, fc5c, fc60, fc64;
    u8 fc68;
} A;
typedef struct {
    u8 b[0x600];
    s32 f600;
} G;
typedef struct {
    G *p;
} GG;

extern GG gArtGallery;
s32 FX_DivS32(s32, s32);

static inline s32 Abs(s32 x) {
    return x < 0 ? -x : x;
}

/* Paints with the brush from the previous position to the stylus one using the 3x3 mask at +0x44; non-zero erase =
 * eraser (color 1), isStart = stroke start. */
void CArtGallery_BrushStroke(A *self, s32 erase, s32 isStart) {
    s32 row = (self->fc5c - 8) >> 2;
    s32 col = (self->fc58 - 0x20) >> 2;
    s32 pr  = self->fc60;
    s32 pc  = self->fc64;
    s32 dx;
    s32 dy;
    s32 steps;
    s32 i;
    if (self->fc68 == 0) {
        return;
    }
    if (isStart != 0) {
        pc = col;
        pr = row;
    }
    dx    = pc - col;
    dy    = pr - row;
    steps = Abs(dx);
    if (Abs(dy) > steps) {
        steps = Abs(dy);
    }
    if (steps > 0) {
        s32 stepX;
        s32 stepY;
        s32 cellX;
        s32 cellY;
        s32 color;
        u8 *mask;
        s32 j;
        s32 k;
        s32 posX;
        s32 posY;
        stepX = FX_DivS32(dx << 12, steps);
        stepY = FX_DivS32(dy << 12, steps);
        posX  = col << 12;
        posY  = row << 12;
        for (i = 0; i <= steps; i++) {
            cellY = (posY + 0x800) >> 12;
            cellX = (posX + 0x800) >> 12;
            if (erase != 0) {
                color = 1;
            } else {
                color = gArtGallery.p->f600;
            }
            mask = self->f44;
            for (j = cellY - 1; j <= cellY + 1; j++) {
                if (j < 0 || j >= 0x20) {
                    mask += 3;
                } else {
                    for (k = cellX - 1; k <= cellX + 1; k++) {
                        if (*mask != 0 && k >= 0 && k < 0x30) {
                            self->b650[j][k] = color;
                        }
                        mask++;
                    }
                }
            }
            posX += stepX;
            posY += stepY;
        }
    } else {
        s32 color;
        u8 *mask;
        s32 j;
        s32 k;
        mask = self->f44;
        if (erase != 0) {
            color = 1;
        } else {
            color = gArtGallery.p->f600;
        }
        for (j = row - 1; j <= row + 1; j++) {
            if (j < 0 || j >= 0x20) {
                mask += 3;
            } else {
                for (k = col - 1; k <= col + 1; k++) {
                    if (*mask != 0 && k >= 0 && k < 0x30) {
                        self->b650[j][k] = color;
                    }
                    mask++;
                }
            }
        }
    }
    self->fc60 = row;
    self->fc64 = col;
}
