/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 RomBin_LoadEntry(M2C_UNK, M2C_UNK, M2C_UNK, s32 *);

/* Loads, decompresses and locks rom.bin file file; release it with RomBin_Unload. */
s32 RomBin_LoadUnpacked(M2C_UNK file) {
    s32 sp0;

    sp0 = 0;
    if (RomBin_LoadEntry(file, 1, 1, &sp0) == 0) {
        return 0;
    }
    return sp0;
}
