/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK Card_ReadAsync(s32, s32, s32, s32, s32);
M2C_UNK Card_Read(s32, s32, s32);
extern u8 gCardPageTypes;
extern u8 gCardPageRecords;
extern u8 data_0213d3a8;

/* Reads size bytes at position position of the page (type type, slot slot, part part) into dest; callback =
 * asynchronous callback. */
void Card_ReadPagePart(s32 manager, s32 type, s32 slot, s32 part, s32 dest, s32 size, s32 position, s32 callback) {
    s32 typeOffset;
    u8 *pageType;
    s32 *tbl;
    s32 *obj;
    s32 addr;
    typeOffset = type * 0x18;
    pageType   = &gCardPageTypes + typeOffset;
    tbl        = *(s32 **) (&gCardPageRecords + typeOffset);
    obj        = (s32 *) tbl[*(s32 *) (pageType + 8) * slot + part];
    addr       = position + (obj[6] * *(s32 *) (pageType + 12) + *(s32 *) (&data_0213d3a8 + typeOffset) + 0x14);
    if (callback != 0) {
        Card_ReadAsync(addr, size, dest, callback, 0);
        return;
    }
    Card_Read(addr, size, dest);
}
