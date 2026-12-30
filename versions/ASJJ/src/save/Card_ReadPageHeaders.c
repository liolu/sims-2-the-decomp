/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 x0;
    s32 count;
    s32 x8;
    u8 *data;
    s32 x10;
    s32 x14;
} Tbl;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 stride;
    s32 x10;
    s32 x14;
} Def;

typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[0xa];
    u8 x12;
    u8 x13;
    s32 idx;
    s32 i;
    u8 x1c;
    u8 x1d;
    u8 x1e;
    u8 x1f;
} Entry;

extern Tbl gCardPageRecords[];
extern Def gCardPageTypes[];
extern u8 *gCardPageTables[];

void Card_Read(void *, s32, void *);

/* Reads and checks the 0x14 byte header of each page of type pageType (magic, version, serial, checksums). */
void Card_ReadPageHeaders(u32 unused, s32 pageType) {
    Tbl *records = &gCardPageRecords[pageType];
    s32 i;
    s32 stride;
    u8 *list;
    Def *typeInfo;
    u16 *word;
    s32 wordsLeft;
    s32 isValid;
    s32 magic;
    u16 sum;
    Entry *e;
    s32 entryOffset;
    s32 dataOffset;

    i = 0;
    if (records->count <= 0) {
        return;
    }
    typeInfo    = &gCardPageTypes[pageType];
    entryOffset = 0;
    stride      = typeInfo->stride;
    dataOffset  = 0;
    do {
        list = gCardPageTables[pageType];
        e    = (Entry *) (list + entryOffset);
        Card_Read(records->data + dataOffset, 0x14, e);
        e->idx = pageType;
        e->i   = i;
        e->x1f = 0;
        e->x1c = 0;
        magic  = *(s32 *) (list + entryOffset);
        if (magic != typeInfo->x0) {
            isValid = 0;
        } else if (e->x4 != typeInfo->x4) {
            isValid = 0;
        } else {
            isValid = 1;
        }
        e->x1d = isValid;
        if (e->x1d) {
            sum       = 0;
            word      = (u16 *) e;
            wordsLeft = 0x14;
            wordsLeft >>= 1;
            while (wordsLeft--) {
                sum += *word++;
            }
            if (sum != 0) {
                e->x1e = 0;
                e->x1f = 1;
                goto next;
            }
        }
        if (e->x12 & 1) {
            e->x1e = 1;
            e->x1f = 1;
        }
    next:
        entryOffset += 0x20;
        dataOffset += stride;
        i++;
    } while (i < records->count);
}
