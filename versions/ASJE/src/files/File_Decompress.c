/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK DC_FlushRange(void *, s32);
M2C_UNK MI_DmaCopy32(s32, void *, void *, s32);
M2C_UNK MI_UncompressLZ16(void *);
M2C_UNK MI_UncompressRL16(void *);
M2C_UNK Mem_UncompressEscapeLz(void *, void *, void *);

typedef struct {
    u32 lo : 4;
    u32 t : 4;
    u32 sz : 24;
} HD;

/* Decompresses source into dest according to the header (0 raw, 1 LZ77, 3 RLE, 6 custom codec, +8 16-bit delta
 * filter) and returns the size. */
u32 File_Decompress(void *source, void *dest) {
    HD *hd = (HD *) source;
    u32 method;
    u32 size;
    u32 i;
    u32 halfCount;

    method = hd->t & ~8;
    size   = hd->sz;
    switch (method) {
        case 0:
            DC_FlushRange(source, size + 4);
            MI_DmaCopy32(3, (u8 *) source + 4, dest, size);
            break;
        case 1:
            MI_UncompressLZ16(source);
            break;
        case 3:
            MI_UncompressRL16(source);
            break;
        case 6:
            Mem_UncompressEscapeLz((u8 *) source + 4, dest, &size);
            break;
        case 2:
        case 4:
        case 5:
        case 7:
        case 8:
            break;
    }
    if (hd->t & 8) {
        i         = 1;
        halfCount = size >> 1;
        if (halfCount > 1) {
            do {
                ((u16 *) dest)[i] = ((u16 *) dest)[i] + ((u16 *) dest)[i - 1];
                i++;
            } while (i < halfCount);
        }
    }
    return hd->sz;
}
