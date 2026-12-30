/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern s32 gRomBinCache;
void RomBin_ReleaseCacheEntry(s32, s32);

/* Releases one reference to rom.bin file fileId; 0xFFFF means no file. */
void RomBin_Unload(s32 fileId) {
    if (fileId == 0xFFFF) {
        return;
    }
    RomBin_ReleaseCacheEntry(gRomBinCache, fileId);
}
