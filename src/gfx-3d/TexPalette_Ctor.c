/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern s32 RomBin_GetFileSize(s32);
extern s32 RomBin_Get(s32);

/* Builds an empty image palette, or one loaded from file fileId if it is not 0xFFFF. */
void *TexPalette_Ctor(void *arg0, u32 fileId) {
    s32 colorData;
    *(s32 *) arg0              = 0;
    *(s16 *) ((u8 *) arg0 + 4) = 0;
    *(u16 *) ((u8 *) arg0 + 6) = 0xFFFF;
    *(s8 *) ((u8 *) arg0 + 8)  = 0;
    if (fileId != 0xFFFF) {
        colorData = RomBin_Get(fileId);
        if (colorData != 0) {
            *(s16 *) ((u8 *) arg0 + 4) = (s16) ((RomBin_GetFileSize(fileId) + 3) & ~3);
            *(s32 *) arg0              = colorData;
            *(s16 *) ((u8 *) arg0 + 6) = (s16) fileId;
            *(s8 *) ((u8 *) arg0 + 8)  = 1;
        }
    }
    return arg0;
}
