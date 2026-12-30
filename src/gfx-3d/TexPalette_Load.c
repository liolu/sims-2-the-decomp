/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

s32 RomBin_GetFileSize(s16);
s32 RomBin_Get(s16);

/* Loads the palette from game file fileId, with its size rounded up to 4 bytes; returns 0 if the file is missing. */
s32 TexPalette_Load(TexPalette *arg0, s16 fileId) {
    s32 colorData;

    colorData = RomBin_Get(fileId);
    if (colorData == 0) {
        return 0;
    }
    arg0->byteSize = (s16) ((RomBin_GetFileSize(fileId) + 3) & ~3);
    arg0->colors   = colorData;
    arg0->fileId   = fileId;
    arg0->loaded   = 1;
    return 1;
}
