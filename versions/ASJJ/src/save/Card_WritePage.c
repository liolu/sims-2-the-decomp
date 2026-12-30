/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 *buf;
    s32 a, b, c, d;
} DS;
extern u8 gCardPageTypes;
extern u8 data_0213d3ac;
extern u8 gCardPageTables;
extern DS gCardWriteTail;
extern u8 data_0213d3b0;
extern u8 data_0213d3a8;
extern void Card_OnFirstBlockWritten();

extern u16 *Mem_NewArray(s32, s32, s32);
extern void strcpy(void *, void *);
extern void Mem_Copy(void *, void *, s32);
extern void Card_WriteAsync(s32, s32, void *, void *, s32);
extern void Card_Write(s32, s32, void *);
extern void Mem_DeleteArray(void *);
extern void Card_RefreshPageTable(s32, s32);

/* Writes data data into a free page of type type (0 "dat", 1 "ptg", 2 "mus", 3 "snd"), slot slot, part part,
 * callback callback. */
void Card_WritePage(s32 manager, s32 type, u8 slot, u8 part, u16 *data, s32 callback) {
    u8 *pageType;
    s32 pageIndex;
    u8 *entry;
    s32 tmpAddr;
    s32 tmp;
    s32 count;
    s32 wordsLeft;
    u16 *word;
    u16 sum;

    tmpAddr              = type * 0x18;
    pageType             = &gCardPageTypes + tmpAddr;
    gCardWriteTail.buf   = Mem_NewArray(0x400, 3, 4);
    pageIndex            = *(s32 *) (&data_0213d3ac + tmpAddr);
    entry                = (u8 *) (*(s32 *) (&gCardPageTables + type * 4) + pageIndex * 32);
    *(s32 *) (entry + 8) = *(s32 *) (&data_0213d3b0 + tmpAddr) + 1;
    entry[0xC]           = slot;
    entry[0xD]           = part;
    *(s32 *) (entry + 4) = *(s32 *) (pageType + 4);
    strcpy(entry, pageType);

    word      = data;
    count     = (*(s32 *) (pageType + 0xC) - 0x14) >> 1;
    wordsLeft = count - 1;
    sum       = 0;
    if (count != 0) {
        do {
            sum = (u16) (sum + *word++);
        } while (wordsLeft-- != 0);
    }
    *(u16 *) (entry + 0x10) = (u16) (0 - sum);
    entry[0x12]             = 0;
    *(u16 *) (entry + 0xE)  = 0;
    {
        enum {
            L14 = 0x14
        } len = L14;
        count = len >> 1;
    }
    wordsLeft = count - 1;
    sum       = 0;
    word      = (u16 *) entry;
    do {
        sum = (u16) (sum + *word++);
    } while (wordsLeft-- != 0);
    *(u16 *) (entry + 0xE) = (u16) (0 - sum);

    tmp     = *(s32 *) (&data_0213d3a8 + tmpAddr);
    tmpAddr = pageIndex * *(s32 *) (pageType + 0xC) + tmp;
    Mem_Copy(gCardWriteTail.buf, entry, 0x14);
    Mem_Copy((u8 *) gCardWriteTail.buf + 0x14, data, 0xEC);
    if (callback != 0) {
        gCardWriteTail.d = callback;
        gCardWriteTail.a = tmpAddr + 0x100;
        gCardWriteTail.b = *(s32 *) (pageType + 0xC) - 0x100;
        gCardWriteTail.c = (s32) data + 0xEC;
        Card_WriteAsync(tmpAddr, 0x100, gCardWriteTail.buf, (void *) Card_OnFirstBlockWritten, 0);
    } else {
        Card_Write(tmpAddr, 0x100, gCardWriteTail.buf);
        Mem_DeleteArray(gCardWriteTail.buf);
        tmp = *(s32 *) (pageType + 0xC) - 0x100;
        if (tmp > 0) {
            Card_Write(tmpAddr + 0x100, tmp, (u8 *) data + 0xEC);
        }
    }
    entry[0x1F] = 1;
    entry[0x1E] = 1;
    entry[0x1D] = 1;
    Card_RefreshPageTable(manager, type);
}
