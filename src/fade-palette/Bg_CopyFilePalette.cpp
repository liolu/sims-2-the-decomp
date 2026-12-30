/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" u16 *RomBin_GetUnpacked(void *);
extern "C" void MIi_CpuCopy16(u16 *, void *, s32);

/* Copies to dest up to colorCount colors of the palette of rom.bin background file fileId, starting at color
 * color. */
extern "C" void Bg_CopyFilePalette(void *dest, void *fileId, s32 color, s32 colorCount) {
    s32 byteCount;
    s32 maxBytes;
    u16 *p;
    u32 paletteKind;
    p           = RomBin_GetUnpacked(fileId);
    paletteKind = (u32) (*p << 0x1E) >> 0x1E;
    switch (paletteKind) {
        case 0:
            byteCount = 0;
            break;
        case 1:
            byteCount = 0x200;
            break;
        case 2:
            byteCount = 0x20;
            break;
        default:
            byteCount = 0;
            break;
    }
    maxBytes = colorCount * 2;
    if (byteCount >= maxBytes) {
        byteCount = maxBytes;
    }
    MIi_CpuCopy16(&(p + 1)[color], dest, byteCount);
}
