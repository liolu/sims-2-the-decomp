/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Tbl {
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
    u8 w;
    u8 h;
} Tbl;

typedef struct Fill {
    void *ent;
    const Tbl *t;
    s32 x;
    s32 y;
    u8 *map;
    u8 *attr;
    u32 *visited; /* 5 words (160 bits) per row */
    u8 fail;
    u8 depth;
} Fill;

/* Recursive flood fill (100 levels at most) from inside the organ: f->fail becomes 1 if the area leaks, meaning
 * the cut is not closed. */
void CAlienAutopsy_FloodFillCut(void *self, Fill *f) {
    s32 i;
    s32 left;
    s32 right;
    s32 x;
    u32 startBit;
    u32 firstBit;
    u32 bit;

    if (f->depth >= 100) {
        f->fail = 1;
        return;
    }
    f->depth++;

    x        = f->x;
    startBit = 1 << (x & 31);

    left = x;
    bit  = startBit;
    while (f->attr[left] == 13 || f->attr[left] == 12 ||
           (f->attr[left] <= 4 && *(f->map + left + (f->t->x0 - f->t->x1)) < 0xc0)) {
        f->visited[left >> 5] |= bit;
        left--;
        bit >>= 1;
        if (bit == 0) {
            bit = 0x80000000;
        }
    }

    right = x;
    bit   = startBit;
    while (f->attr[right] == 13 || f->attr[right] == 12 ||
           (f->attr[right] <= 4 && *(f->map + right + (f->t->x0 - f->t->x1)) < 0xc0)) {
        f->visited[right >> 5] |= bit;
        right++;
        bit <<= 1;
        if (bit == 0) {
            bit = 1;
        }
    }

    if (f->attr[left] >= 14 || f->attr[right] >= 14) {
        f->fail = 1;
        return;
    }

    f->y--;
    f->map -= 0x100;
    f->attr -= f->t->w;
    f->visited -= 5;
    firstBit = 1 << ((left + 1) & 31);
    bit      = firstBit;
    for (i = left + 1; i < right && f->fail == 0; i++) {
        if (!(bit & f->visited[i >> 5])) {
            u8 tissue = f->attr[i];
            if (tissue == 13 || (*(f->map + i + (f->t->x0 - f->t->x1)) < 0xc0 && tissue <= 12)) {
                f->x = i;
                CAlienAutopsy_FloodFillCut(self, f);
            }
        }
        bit <<= 1;
        if (bit == 0) {
            bit = 1;
        }
    }

    f->y += 2;
    f->map += 0x200;
    f->attr += f->t->w * 2;
    f->visited += 10;
    for (left++; left < right && f->fail == 0; left++) {
        if (!(firstBit & f->visited[left >> 5])) {
            u8 tissue = f->attr[left];
            if (tissue == 13 || (*(f->map + left + (f->t->x0 - f->t->x1)) < 0xc0 && tissue <= 12)) {
                f->x = left;
                CAlienAutopsy_FloodFillCut(self, f);
            }
        }
        firstBit <<= 1;
        if (firstBit == 0) {
            firstBit = 1;
        }
    }

    f->y--;
    f->map -= 0x100;
    f->attr -= f->t->w;
    f->visited -= 5;
    f->depth--;
}
