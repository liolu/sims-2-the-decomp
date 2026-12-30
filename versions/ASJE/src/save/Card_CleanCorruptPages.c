/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Col4 {
    u8 a, b, c, d;
} Col4;

typedef struct Rec {
    Col4 col;
    s32 e;
    s32 f;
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
    s32 x0;
    s32 count;
    s32 x8;
    s32 base;
    s32 x10;
    s32 x14;
} T1;

typedef struct T2 {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 stride;
    s32 x10;
    s32 x14;
} T2;

extern Rec data_02131880;
extern T1 gCardPageRecords[];
extern T2 gCardPageTypes[];
extern Ent *gCardPageTables[];

void sprintf(Rec *dst, Rec *src);
u16 Card_ComputeChecksum(s32 a, s32 b);
u8 Card_Write(s32 a, s32 b, Rec *c);
void Card_RefreshPageTable(s32 a, s32 b);

/* At startup, checks the data of the four page types and clears the header of pages with a wrong checksum. */
void Card_CleanCorruptPages(s32 manager) {
    Rec blankHeader;
    s32 i;
    s32 j;
    Ent *page;
    s32 stride;
    u8 isValid;
    T1 *records;
    T2 *pageType;

    sprintf(&blankHeader, &data_02131880);
    blankHeader.i = 0;
    records       = gCardPageRecords;
    pageType      = gCardPageTypes;
    for (i = 0; i < 4; i++, records++, pageType++) {
        for (j = 0; j < records->count; j++) {
            page = &gCardPageTables[i][j];
            if (page->active != 0) {
                if (page->computed != 0) {
                    isValid = page->result;
                } else {
                    stride         = gCardPageTypes[page->idx].stride;
                    page->result   = (u16) (Card_ComputeChecksum(page->n * stride + gCardPageRecords[page->idx].base + 0x14,
                                                                 stride - 0x14) -
                                          page->r.j) == 0;
                    page->computed = 1;
                    isValid        = page->result;
                }
                if (isValid == 0) {
                    page->r.col  = blankHeader.col;
                    page->r.e    = blankHeader.e;
                    page->r.f    = blankHeader.f;
                    page->r.g    = blankHeader.g;
                    page->r.h    = blankHeader.h;
                    page->r.i    = blankHeader.i;
                    page->r.j    = blankHeader.j;
                    page->r.k    = blankHeader.k;
                    page->r.l    = blankHeader.l;
                    page->active = 0;
                    Card_Write(j * pageType->stride + records->base, 0x14, &blankHeader);
                }
            }
        }
        Card_RefreshPageTable(manager, i);
    }
}
