/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[0x300];
} Blk;
typedef struct {
    u8 p0[0x2c];
    s32 f2c;
    u8 p1[4];
    s32 f34;
    u8 p2[0x10];
    Blk b48;
    s32 f648;
    u8 f64c, f64d, f64e;
    u8 p3;
    Blk b650;
    s32 fc50;
    u8 fc54, fc55, fc56;
    u8 p4;
    s32 fc58, fc5c, fc60, fc64;
    u8 fc68;
} A;
typedef struct {
    Blk b;
    s32 f600;
    u8 f604, f605, f606;
} G;
typedef struct {
    G *p;
} GG;

extern GG gArtGallery;
void CArtGallery_BrushStroke(void *, s32, s32);
void Painting_DrawLine(void *, s32, s32, s32, s32);
void Painting_DrawRect(void *, s32, s32, s32, s32, s32);

/* While the stylus drags, applies the tool +0x34: 0 brush, 1 eraser, 2 line, 4 rectangle, 5 filled rectangle;
 * shapes restart from the saved canvas. */
void CArtGallery_UpdateDrag(A *self) {
    G *canvas;
    s32 row;
    s32 col;
    s32 filled;

    switch (self->f34) {
        case 0:
        case 1:
            CArtGallery_BrushStroke(self, self->f34 == 1 ? 1 : 0, 0);
            break;
        case 2:
            canvas     = gArtGallery.p;
            self->b650 = canvas->b;
            self->fc50 = canvas->f600;
            self->fc54 = canvas->f604;
            self->fc55 = canvas->f605;
            self->fc56 = canvas->f606;
            if (self->fc68 == 0) {
                return;
            }
            row = (self->fc5c - 8) >> 2;
            col = (self->fc58 - 0x20) >> 2;
            if (row == self->fc60 && col == self->fc64) {
                *(u8 *) ((u8 *) (row * 0x30 + (s32) self) + col + 0x650) = gArtGallery.p->f600;
            } else {
                Painting_DrawLine(&self->b650, self->fc64, self->fc60, col, row);
            }
            break;
        case 4:
        case 5:
            filled     = self->f34 == 5 ? 1 : 0;
            canvas     = gArtGallery.p;
            self->b650 = canvas->b;
            self->fc50 = canvas->f600;
            self->fc54 = canvas->f604;
            self->fc55 = canvas->f605;
            self->fc56 = canvas->f606;
            if (self->fc68 == 0) {
                return;
            }
            row = (self->fc5c - 8) >> 2;
            col = (self->fc58 - 0x20) >> 2;
            if (row == self->fc60 && col == self->fc64) {
                *(u8 *) ((u8 *) (row * 0x30 + (s32) self) + col + 0x650) = gArtGallery.p->f600;
            } else {
                Painting_DrawRect(&self->b650, self->fc64, self->fc60, col, row, filled);
            }
            break;
    }
}
