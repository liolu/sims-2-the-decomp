/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad0[8];
    s32 stride;   /* 0x08 */
    s32 bpe;      /* 0x0c */
    u8 pad10[4];
    u8 *screen;   /* 0x14 */
    u8 pad18[0xc];
    u8 flag;      /* 0x24 */
    u8 pad25[3];
    u16 *map;     /* 0x28 */
    s32 mapH;     /* 0x2c */
    s32 mapW;     /* 0x30 */
    u8 pad34[4];
    s32 tileAdd;  /* 0x38 */
    s32 fill;     /* 0x3c */
} BgLayer;

extern void Mem_Set(void *p, s32 v, s32 n);

/* Copies into the screen map rows rowStart (rowCount rows) and columns colStart (colCount columns) of the large
 * map of the scroller. */
void CSimpleScroller_DrawTiles(BgLayer *self, s32 rowStart, s32 rowCount, s32 colStart, s32 colCount) {
    s32 firstCol;
    s32 cols;
    s32 step;
    s32 end;
    s32 i;
    u8 *row;
    s32 off;
    s32 cnt;
    u16 *src;

    firstCol = colStart;
    if (self->flag == 0) {
        cols = colCount;
        step = 1;
    } else {
        colCount += colCount & 1;
        firstCol = colStart & ~1;
        cols     = colCount >> 1;
        step     = 2;
    }
    end = rowStart + rowCount;
    for (; rowStart < end; rowStart++) {
        if (rowStart < 0 || rowStart >= self->mapH) {
            Mem_Set(self->screen + (rowStart & 0x1f) * self->stride, self->fill, colCount * self->bpe);
        } else {
            row = self->screen + (rowStart & 0x1f) * self->stride;
            off = (firstCol & 0x1f) * self->bpe;
            i   = firstCol;
            cnt = cols;
            while (i < 0 && cnt-- > 0) {
                *(u16 *) (row + off) = 0;
                off                  = (off + 2) & (self->stride - 1);
                i += step;
            }
            src = (u16 *) ((u8 *) self->map + (rowStart * self->mapW + i) * self->bpe);
            while (i < self->mapW && cnt-- > 0) {
                *(u16 *) (row + off) = *src++ + self->tileAdd;
                off                  = (off + 2) & (self->stride - 1);
                i += step;
            }
            while (i >= self->mapW && cnt-- > 0) {
                *(u16 *) (row + off) = 0;
                off                  = (off + 2) & (self->stride - 1);
            }
        }
    }
}
