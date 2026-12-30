/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 priority : 2;
    u16 charBase : 3;
    u16 unk5 : 2;
    u16 colors256 : 1;
    u16 screenBase : 5;
    u16 wrap : 1;
    u16 size : 2;
} U16One;
typedef struct {
    u16 type : 2;
    u16 kind : 3;
    u16 comp : 2;
    u16 pad : 5;
    u16 n : 4;
} Hdr;
typedef struct {
    u16 lo, hi;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

extern s32 gScreen;
Hdr *RomBin_GetUnpacked(void *);
void Palette_LoadBgData(void *, s32, s32);
void Mem_Copy(void *dst, void *src, u32 size);
U16Pair Bg_CopyMapRect(void *a, u32 b, s32 c, s32 d, U8Quad e, U16Pair f, s32 g, s32 h, u8 i);
s32 Bg_GetTileBlockAddress(s32);
void MI_UncompressRL16(void *, void *);
void MI_UncompressLZ16(void *, void *);
void Mem_UncompressEscapeLz(void *, void *, void *);

/* Loads a background file of rom.bin (palette, map, tiles or image) according to a control register; flags 1 no
 * palette, 2 no map, 4 no tiles. */
U16Pair Bg_LoadFileWithControl(U16One control, void *fileId, s32 tile, void *layer, s32 destColor, s32 firstColor,
                               s32 colorCount, U16Pair destPos, U8Quad rect, s32 flags) {
    volatile U16Pair res;
    volatile U16Pair t1c;
    volatile U16Pair t20;
    volatile U16Pair t24;
    volatile U16Pair t28;
    volatile U16Pair t2c;
    volatile U16Pair t30;
    volatile U16Pair t34;
    volatile U16Pair zero;
    s32 b;
    Hdr *hdr;
    U16Pair *z;
    u16 *data;
    u8 *p;
    s32 off;
    s32 paletteBytes;
    s32 count;
    s32 sh;
    s32 mode;
    s32 comp;
    s32 dst;
    u16 sz;

    hdr   = RomBin_GetUnpacked(fileId);
    z     = (U16Pair *) &zero;
    z->lo = 0;
    z->hi = 0;
    res   = zero;
    data  = (u16 *) hdr + 1;
    off   = (hdr->n) * ((flags & 0x40) ? 0x100 : 0x10);
    if (colorCount <= 0) {
        colorCount = 0x100;
    }
    switch (hdr->type) {
        case 0:
            paletteBytes = 0;
            break;
        case 1:
            paletteBytes = 0x200;
            break;
        case 2:
            paletteBytes = 0x20;
            break;
        default:
            paletteBytes = 0;
            break;
    }
    if (paletteBytes == 0) {
        flags |= 1;
    }
    firstColor += off;
    destColor += off;
    if ((flags & 1) == 0) {
        count = paletteBytes / 2 - firstColor;
        if (count >= colorCount) {
            count = colorCount;
        }
        if (count > 0 && (u8) (flags & 0x40) == 0) {
            Palette_LoadBgData(data + firstColor, destColor, count);
        }
    }
    p = (u8 *) data + paletteBytes;
    switch (hdr->kind) {
        case 1:
            if ((flags & 8) == 0) {
                t2c.lo = ((u16 *) p)[2];
                t2c.hi = ((u16 *) p)[3];
                Mem_Copy((void *) ((gScreen << 21) + 0x6000000), p + 8, (((u16 *) p)[0] << 16) | ((u16 *) p)[1]);
                t1c = t2c;
                res = t1c;
            }
            break;
        case 2:
            flags |= 4;
        case 6:
            if ((flags & 2) == 0) {
                b = (flags & 0x200) != 0;
                if (flags & 0x100) {
                    if (flags & 0x40) {
                        sh = destColor / 256;
                    } else {
                        sh = destColor / 16;
                    }
                } else {
                    sh = 0;
                }
                if (flags & 0x80) {
                    mode = 2;
                } else if (flags & 0x10) {
                    mode = 1;
                } else {
                    mode = 0;
                }
                t20 = Bg_CopyMapRect(p, control.screenBase, control.size, mode, rect, destPos, tile, sh, b);
                res = t20;
            } else {
                {
                    u16 x, y;
                    t30.lo = ((u16 *) p)[0];
                    x      = t30.lo;
                    t30.hi = ((u16 *) p)[1];
                    y      = t30.hi;
                    t24.lo = x;
                    x      = t24.lo;
                    t24.hi = y;
                    y      = t24.hi;
                    res.lo = x;
                    res.hi = y;
                }
            }
            {
                u16 x, y;
                t34.lo = ((u16 *) p)[0];
                x      = t34.lo;
                t34.hi = ((u16 *) p)[1];
                y      = t34.hi;
                t28.lo = x;
                x      = t28.lo;
                t28.hi = y;
                y      = t28.hi;
                count  = x * y;
            }
            if ((u8) (flags & 0x10) == 0) {
                count <<= 1;
            }
            p += ((count + 3) & ~3) + 4;
        case 4:
            if ((flags & 4) == 0) {
                comp = hdr->comp;
                dst  = Bg_GetTileBlockAddress(control.charBase);
                if ((u8) (flags & 0x20)) {
                    dst += tile << 6;
                } else {
                    dst += tile << 5;
                }
                sz = *(u16 *) p;
                switch (comp) {
                    case 0:
                        Mem_Copy((void *) dst, p + 2, sz);
                        break;
                    case 1:
                        MI_UncompressRL16(p + 2, (void *) dst);
                        break;
                    case 2:
                        MI_UncompressLZ16(p + 2, (void *) dst);
                        break;
                    case 3:
                        Mem_UncompressEscapeLz(p + 2, (void *) dst, 0);
                        break;
                }
            }
            break;
    }
    return res;
}
