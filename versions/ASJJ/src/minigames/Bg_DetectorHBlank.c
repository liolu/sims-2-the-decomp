/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct HTbl {
    u32 aff[768];
    u16 win[264];
} HTbl;

typedef struct Oam {
    u16 a0;
    u16 a1;
    u16 a2;
    u16 a3;
} Oam;

extern void (*gHBlankCallback)(s32);
extern u8 gScreen;
extern HTbl data_027e00fc;
extern u32 *data_027e20cc;
extern u16 *data_027e20d0;
extern s32 data_027e20d4;

/* HBlank interrupt of the metal detector: per-line affine table, plus palette, blending and sprite offset between
 * lines 0x23 and 0x7A. */
void Bg_DetectorHBlank(void) {
    s32 line = *(volatile u16 *) 0x4000006;
    u32 *dst;
    u32 *src;
    u16 *lineData;
    s32 i;
    s32 j;

    if (line == 0x106) {
        dst    = data_027e20cc;
        dst[0] = data_027e00fc.aff[0];
        dst[1] = data_027e00fc.aff[1];
        dst[2] = data_027e00fc.aff[2];
        dst[3] = data_027e00fc.aff[3];
    }
    if (line > 0xBF) {
        *(u32 *) ((u32) &gScreen + 0x3FF8) |= 2;
        return;
    }
    if (line == 0 && data_027e20d0 != 0) {
        data_027e20d4 = (s32) (((Oam *) 0x7000400)[*data_027e20d0 & 0xFF].a1 << 23) >> 23;
    }
    i      = (line + 1) * 4;
    src    = &data_027e00fc.aff[i];
    dst    = data_027e20cc;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    if (line > 0x22 && line < 0x7B) {
        j                  = (line - 0x23) * 3;
        lineData           = &((HTbl *) (u32) &data_027e00fc)->win[j];
        *(u16 *) 0x50005E0 = lineData[0];
        *(u16 *) 0x4001052 = lineData[1];
        if (data_027e20d0 != 0) {
            ((Oam *) 0x7000400)[*data_027e20d0 & 0xFF].a1 =
                (((Oam *) 0x7000400)[*data_027e20d0 & 0xFF].a1 & 0xFE00) | ((data_027e20d4 + (s16) lineData[2]) & 0x1FF);
        }
    }
    if (gHBlankCallback != 0) {
        gHBlankCallback(line);
    }
    *(u32 *) ((u32) &gScreen + 0x3FF8) |= 2;
}
