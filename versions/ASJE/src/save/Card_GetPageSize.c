/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK data_0211e5ec;

/* Returns the size of a page of type pageType; a non zero payloadOnly removes the 0x14 header bytes. */
s32 Card_GetPageSize(s32 manager, s32 pageType, s32 payloadOnly) {
    if (payloadOnly != 0) {
        return *(s32 *) ((u8 *) &data_0211e5ec + pageType * 0x18) - 0x14;
    }
    return *(s32 *) ((u8 *) &data_0211e5ec + pageType * 0x18);
}
