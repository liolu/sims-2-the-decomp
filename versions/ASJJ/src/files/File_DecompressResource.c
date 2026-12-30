/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void DC_FlushRange(s32 a, s32 b);
void MI_DmaCopy32(u32 a, const void *b, void *c, u32 d);
void MI_UncompressLZ16(void);
void MI_UncompressHuffman(void);
void MI_UncompressRL16(void);
void Mem_UncompressEscapeLz(void *a, void *b, void *c);

typedef struct {
    u32 lo : 4;
    u32 ty : 4;
    u32 sz : 24;
} HD2;

/* Like File_Decompress, with Huffman (type 2) too; used by the rom.bin loader. */
u32 File_DecompressResource(u8 *source, u16 *dest) {
    HD2 *hd = (HD2 *) source;
    u32 i;
    u32 halfCount;
    s32 size;
    u32 method;

    method = hd->ty & ~8;
    size   = hd->sz;
    switch (method) {
        case 0:
            DC_FlushRange((s32) source, size + 4);
            DC_FlushRange((s32) dest, size);
            MI_DmaCopy32(3, source + 4, dest, size);
            break;
        case 1:
            MI_UncompressLZ16();
            break;
        case 2:
            MI_UncompressHuffman();
            break;
        case 3:
            MI_UncompressRL16();
            break;
        case 6:
            Mem_UncompressEscapeLz(source + 4, dest, &size);
            break;
        case 8:
            break;
    }
    if (hd->ty & 8) {
        i         = 1;
        halfCount = (u32) size >> 1;
        if (halfCount > 1) {
            do {
                dest[i] = (u16) (dest[i] + dest[i - 1]);
                i++;
            } while (i < halfCount);
        }
    }
    return hd->sz;
}
