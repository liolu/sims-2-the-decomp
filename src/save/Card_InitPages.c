/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 gCardPageTypes[];
extern void *gCardPages;
extern s32 gCardPageTables[];
extern u8 gCardPageRecords[];
s32 Mem_NewArray(s32, s32, s32);
void Card_RefreshPageTable(void *, s32);
void Card_ReadPageHeaders(void *, s32);

/* Builds the save page manager (gCardPages): allocates the tables of the four types and reads all the headers. */
void *Card_InitPages(void *manager) {
    s32 base;
    s32 typeIndex;
    u8 *record;
    u8 *pageType;
    base                  = 0;
    gCardPages            = manager;
    record                = gCardPageRecords;
    pageType              = gCardPageTypes;
    typeIndex             = 0;
    *((s8 *) manager + 5) = 0;
    do {
        if (*(u8 *) (pageType + 0x14) != 0) {
            *(s32 *) (record + 8) = *(s32 *) (pageType + 8);
        } else {
            *(s32 *) (record + 8) = *(s32 *) (pageType + 8) * 3;
        }
        *(s32 *) (record + 4)      = *(s32 *) (record + 8) + *(s32 *) (pageType + 0x10);
        gCardPageTables[typeIndex] = Mem_NewArray(*(s32 *) (record + 4) << 5, 3, 4);
        *(s32 *) (record + 0)      = Mem_NewArray(*(s32 *) (record + 8) * 4, 3, 4);
        *(s32 *) (record + 0xC)    = base;
        base += *(s32 *) (record + 4) * *(s32 *) (pageType + 0xC);
        Card_ReadPageHeaders(manager, typeIndex);
        Card_RefreshPageTable(manager, typeIndex);
        record += 0x18;
        pageType += 0x18;
        typeIndex += 1;
    } while (typeIndex < 4);
    return manager;
}
