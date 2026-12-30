/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gCardPageTypes;
extern u8 data_0213d8cc;
extern u8 gCardPageTables;
extern u8 data_0213d8d0;
extern u8 gCardWriteTail;
extern u8 data_0213d8c8;

s32 Mem_NewArray(s32, s32, s32);
void strcpy(void *, void *);
void Card_WriteAsync(s32, s32, void *, s32, s32);
void Card_Write(s32, s32, void *);
void Mem_DeleteArray(s32);
void Card_RefreshPageTable(u8 *, s32);
void Card_OnFirstBlockWritten(void);

/* Deletes the page of type type, slot slot, part part by writing a header marked deleted; callback = asynchronous
 * callback. */
void Card_DeletePage(u8 *manager, s32 type, s32 slot, s32 part, s32 callback) {
    u8 *pageType;
    s32 pageIndex;
    u8 *entry;
    s32 typeOffset;
    u16 *word;
    s32 count;
    u32 sum;
    s32 buffer;
    s32 tmp;
    enum {
        SZ = 0x14
    } sz;

    typeOffset               = type * 0x18;
    pageType                 = &gCardPageTypes + typeOffset;
    buffer                   = Mem_NewArray(0x400, 3, 4);
    pageIndex                = *(s32 *) (&data_0213d8cc + typeOffset);
    entry                    = (u8 *) (*(s32 *) (&gCardPageTables + type * 4) + (pageIndex << 5));
    tmp                      = *(s32 *) (&data_0213d8d0 + typeOffset);
    *(s32 *) &gCardWriteTail = buffer;
    *(s32 *) (entry + 0x8)   = tmp + 1;
    *(u8 *) (entry + 0xC)    = slot;
    *(u8 *) (entry + 0xD)    = part;
    *(s32 *) (entry + 0x4)   = *(s32 *) (pageType + 0x4);
    strcpy(entry, pageType);
    *(u8 *) (entry + 0x12) = 1;
    sz                     = SZ;
    count                  = (sz >> 1) - 1;
    sum                    = 0;
    word                   = (u16 *) entry;
    *(u16 *) (entry + 0xE) = 0;
    do {
        sum = (u16) (sum + *word++);
    } while (count-- != 0);
    *(u16 *) (entry + 0xE) = (u16) (0 - sum);
    tmp                    = *(s32 *) (&data_0213d8c8 + typeOffset);
    pageIndex              = pageIndex * *(s32 *) (pageType + 0xC) + tmp;
    if (callback != 0) {
        *(s32 *) (&gCardWriteTail + 0x10) = callback;
        *(s32 *) (&gCardWriteTail + 0x8)  = 0;
        Card_WriteAsync(pageIndex, 0x14, entry, (s32) Card_OnFirstBlockWritten, 0);
    } else {
        Card_Write(pageIndex, 0x14, entry);
        Mem_DeleteArray(*(s32 *) &gCardWriteTail);
    }
    *(u8 *) (entry + 0x1F) = 1;
    *(u8 *) (entry + 0x1E) = 1;
    *(u8 *) (entry + 0x1D) = 1;
    Card_RefreshPageTable(manager, type);
}
