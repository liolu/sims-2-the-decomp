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

typedef struct CopyJob {
    void *buf;
    s32 type;
    s32 slot;
    s32 g;
    s32 seq;
    s32 srcPage;
    s32 dstPage;
    s32 remaining;
    void (*done)(s32);
    s32 pos;
    u8 readNext;
} CopyJob;

typedef struct T1 {
    Ent **grid;
    s32 count;
    s32 size;
    s32 base;
    s32 freePage;
    s32 seq;
} T1;

typedef struct T2 {
    s32 x0;
    s32 x4;
    s32 w;
    s32 stride;
    s32 x10;
    s32 x14;
} T2;

typedef struct Mgr {
    s32 x0;
    u8 ok;
    u8 x5;
} Mgr;

extern CopyJob data_0213d370;
extern T1 gCardPageRecords[];
extern T2 gCardPageTypes[];
extern Ent *gCardPageTables[];
extern Mgr *gCardPages;

u8 Card_IsLastAccessOk(void);
void Card_WriteAsync(s32, s32, void *, void (*)(s32), s32);
void Mem_DeleteArray(void *);
void Card_CopyPageStep(s32);
void Card_RefreshPageTable(Mgr *, s32);
void strcpy(void *, void *);

static inline u16 CalcSum(u16 *q, s32 n) {
    u16 sum = 0;
    n >>= 1;
    while (n--) {
        sum += *q++;
    }
    return -sum;
}

/* Page copy driver, called again each time a page is done: checks the last write, then takes the next page of the
   slot. A valid source page is copied by Card_CopyPageStep; otherwise only a fresh record header is written. */

/* Moves to the next page of a slot copy and ends by calling the callback once all pages are copied. */
void Card_CopyNextPage(s32 userArg) {
    T2 *pageType = &gCardPageTypes[data_0213d370.type];
    Ent *e;
    Ent *src;
    s32 dstAddr;
    s32 width;

    if (data_0213d370.remaining < pageType->w) {
        gCardPages->ok = Card_IsLastAccessOk();
        if (gCardPages->ok == 0) {
            Mem_DeleteArray(data_0213d370.buf);
            gCardPageTables[data_0213d370.type][data_0213d370.dstPage].active = 0;
            if (data_0213d370.done) {
                data_0213d370.done(userArg);
            }
            return;
        }
        Card_RefreshPageTable(gCardPages, data_0213d370.type);
    }
    if (data_0213d370.remaining-- == 0) {
        Mem_DeleteArray(data_0213d370.buf);
        if (data_0213d370.done) {
            data_0213d370.done(userArg);
        }
        return;
    }
    data_0213d370.dstPage = gCardPageRecords[data_0213d370.type].freePage;
    if (data_0213d370.slot >= 0) {
        width = gCardPageTypes[data_0213d370.type].w;
        src   = gCardPageRecords[data_0213d370.type].grid[width * data_0213d370.slot + data_0213d370.remaining];
        if (src != 0 && !(src->r.k & 1)) {
            data_0213d370.srcPage =
                gCardPageRecords[data_0213d370.type].grid[pageType->w * data_0213d370.slot + data_0213d370.remaining]->n;
            data_0213d370.pos      = 0;
            data_0213d370.readNext = 1;
            Card_CopyPageStep(0);
            return;
        }
    }
    e           = &gCardPageTables[data_0213d370.type][data_0213d370.dstPage];
    dstAddr     = data_0213d370.dstPage * pageType->stride + gCardPageRecords[data_0213d370.type].base;
    e->computed = 1;
    e->result   = 1;
    e->active   = 1;
    e->r.f      = data_0213d370.seq++;
    e->r.g      = data_0213d370.g;
    e->r.h      = data_0213d370.remaining;
    e->r.e      = pageType->x4;
    strcpy(e, pageType);
    e->r.k = 1;
    e->r.i = 0;
    e->r.i = CalcSum((u16 *) e, sizeof(Rec));
    Card_WriteAsync(dstAddr, sizeof(Rec), e, Card_CopyNextPage, 0);
}
