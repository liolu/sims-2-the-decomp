/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK RomBin_TreeFind(void **, M2C_UNK, s16 *);

/* Returns the free value (+4) attached to file fileId of rom.bin cache arg0. */
s32 RomBin_GetCacheUserValue(M2C_UNK arg0, s16 fileId) {
    void *sp4;
    s16 sp0;

    sp0 = fileId;
    RomBin_TreeFind(&sp4, arg0, &sp0);
    return M2C_FIELD(M2C_FIELD(sp4, void **, 0x10), s32 *, 4);
}
