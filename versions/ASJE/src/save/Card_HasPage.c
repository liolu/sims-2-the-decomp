/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK data_0211e5e8;
extern M2C_UNK gCardPageRecords;

/* Returns 1 if the page of type type, slot slot, part part exists and is not marked deleted. */
s32 Card_HasPage(s32 unused, s32 type, s32 slot, s32 part) {
    s32 width;
    void **table;
    void *p;
    width = *(s32 *) ((u8 *) &data_0211e5e8 + (type * 0x18));
    table = *(void ***) ((u8 *) &gCardPageRecords + (type * 0x18));
    p     = table[width * slot + part];
    if (p != NULL) {
        if ((*((u8 *) p + 0x12) & 1) == 0) {
            return 1;
        }
    }
    return 0;
}
