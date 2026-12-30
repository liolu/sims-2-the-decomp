/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Col4 {
    u8 a, b, c, d;
} Col4;

typedef struct Rec {
    Col4 col;
    s32 e;
    u32 f;
    u8 g, h;
    u16 i;
    u16 j;
    u8 k, l;
} Rec;

typedef struct Ent {
    Rec r;
    s32 idx;
    s32 n;
    u8 x1c;
    u8 active;
    u8 result;
    u8 computed;
} Ent;

typedef struct T1 {
    Ent **grid;
    s32 count;
    s32 size;
    s32 base;
    s32 x10;
    u32 x14;
} T1;

typedef struct T2 {
    s32 x0;
    s32 x4;
    s32 w;
    s32 stride;
    s32 x10;
    s32 x14;
} T2;

extern T1 gCardPageRecords[];
extern T2 gCardPageTypes[];
extern Ent *gCardPageTables[];

u16 Card_ComputeChecksum(s32 a, s32 b);

/* For page type pageType, finds the latest valid page of each slot, the next free page and the highest serial
 * number. */
void Card_RefreshPageTable(u8 *manager, s32 pageType) {
    T1 *records = &gCardPageRecords[pageType];
    s32 i;
    s32 cell;
    s32 newestIndex;
    u32 newestSeq;
    s32 j;
    Ent *e;
    Ent *previous;
    s32 stride;
    u8 isValid;

    for (i = 0; i < records->size; i++) {
        records->grid[i] = 0;
    }
    newestSeq   = 0;
    newestIndex = -1;
    for (j = 0; j < records->count; j++) {
        e      = &gCardPageTables[pageType][j];
        e->x1c = 0;
        if (e->active != 0) {
            if (e->computed != 0) {
                isValid = e->result;
            } else {
                stride    = gCardPageTypes[e->idx].stride;
                e->result = (u16) (Card_ComputeChecksum(e->n * stride + gCardPageRecords[e->idx].base + 0x14, stride - 0x14) -
                                   e->r.j) == 0;
                e->computed = 1;
                isValid     = e->result;
            }
            if (isValid == 0) {
                manager[5] = 1;
            } else {
                cell     = e->r.g * gCardPageTypes[pageType].w + e->r.h;
                previous = records->grid[cell];
                if (previous != 0) {
                    if (previous->r.f < e->r.f) {
                        previous->x1c       = 0;
                        e->x1c              = 1;
                        records->grid[cell] = e;
                    } else {
                        e->x1c = 0;
                    }
                } else {
                    e->x1c              = 1;
                    records->grid[cell] = e;
                }
                if (e->r.f > newestSeq) {
                    newestSeq   = e->r.f;
                    newestIndex = j;
                }
            }
        }
    }
    records->x14 = newestSeq;
    records->x10 = -1;
    if (records->count != 0) {
        s32 n;
        s32 candidate;
        for (n = 0; n < records->count; n++) {
            candidate = n + (newestIndex + 1);
            if (candidate >= records->count) {
                candidate -= records->count;
            }
            if (gCardPageTables[pageType][candidate].x1c == 0) {
                records->x10 = candidate;
                return;
            }
        }
    }
}
