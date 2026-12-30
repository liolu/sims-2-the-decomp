#include "m2c.h"

M2C_UNK RomBin_PurgeCache(s32, M2C_UNK);
extern s32 gRomBinCache;

/* Called every frame: frees the expired rom.bin temporary files, or all of them if purgeAll is non-zero. */
void RomBin_UpdateCache(s32 purgeAll) {
    M2C_UNK flag;

    if (purgeAll != 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    RomBin_PurgeCache(gRomBinCache, flag);
}
