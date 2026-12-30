/* compiler: 1.2/sp2p3 */
#include "m2c.h"
s32 Mem_NewArray(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Card_CopyNextPage(M2C_UNK);
extern u8 data_0211e5e8;
extern u8 data_0213d750;
extern u8 data_0213d790;

/* Copies all pages of pageType pageType from srcSlot srcSlot to srcSlot dstSlot, then calls callback; a missing
 * source is marked deleted. */
void Card_CopySlotAsync(s32 manager, s32 pageType, s32 srcSlot, s32 dstSlot, s32 callback) {
    s32 typeOffset;
    M2C_FIELD(&data_0213d750, s32 *, 0)    = Mem_NewArray(0x400, 3, 4);
    typeOffset                             = pageType * 0x18;
    M2C_FIELD(&data_0213d750, s32 *, 4)    = pageType;
    M2C_FIELD(&data_0213d750, s32 *, 0xC)  = dstSlot;
    M2C_FIELD(&data_0213d750, s32 *, 8)    = srcSlot;
    M2C_FIELD(&data_0213d750, s32 *, 0x1C) = *(s32 *) (&data_0211e5e8 + typeOffset);
    M2C_FIELD(&data_0213d750, s32 *, 0x20) = callback;
    M2C_FIELD(&data_0213d750, s32 *, 0x10) = *(s32 *) (&data_0213d790 + typeOffset) + 1;
    Card_CopyNextPage(0);
}
