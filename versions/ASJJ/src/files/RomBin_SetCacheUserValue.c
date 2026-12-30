/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK RomBin_TreeFind(void **, M2C_UNK, s16 *);

/* Attaches value value to file fileId of rom.bin cache arg0. */
void RomBin_SetCacheUserValue(M2C_UNK arg0, s16 fileId, s32 value) {
    void *sp4;
    s16 sp0;

    sp0 = fileId;
    RomBin_TreeFind(&sp4, arg0, &sp0);
    M2C_FIELD(M2C_FIELD(sp4, void **, 0x10), s32 *, 4) = value;
}
