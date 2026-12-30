/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CListManager_CtorWithBlockSize(void *, M2C_UNK);
extern void *gRomBinCache;

/* Builds the cache of rom.bin files and stores it in gRomBinCache. */
void *RomBin_CacheCtor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0)   = 0;
    M2C_FIELD(arg0, s32 *, 4)   = 0;
    M2C_FIELD(arg0, void **, 8) = (void *) (arg0 + 4);
    CListManager_CtorWithBlockSize(arg0 + 0xC, 0x32);
    gRomBinCache = arg0;
    return arg0;
}
