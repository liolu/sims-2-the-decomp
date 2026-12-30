/* compiler: 1.2/sp2p3 -thumb -pragma "opt_arithtransformation off" */
#include "m2c.h"
#include "nds_regs.h"

typedef volatile u16 vu16;
typedef volatile u64 vu64;
typedef volatile s32 vs32;

typedef struct Cfg {
    u8 pad[0x2f];
    u8 flags;
} Cfg;

extern Cfg *gMusicModule;
extern s32 *data_02136ba8;
extern s32 *data_02136ba4;
extern u16 data_021281bc[];
extern u16 data_02127b7c[];

/* Returns pitch pitch shifted by slide steps: linear slide with tables if bit 8 of the module (+0x2F) is set, else
 * an Amiga-like period slide. */
s32 Music_SlidePitch(s32 pitch, s32 slide) {
    s64 divisor;

    if (slide == 0) {
        return pitch;
    }
    if (gMusicModule->flags & 8) {
        if (slide > 0) {
            if (slide > 0x3ff) {
                slide = 0x3ff;
            }
            pitch = pitch / 64;
            pitch = pitch * (data_02136ba8[slide >> 2] / 64) / 16 / 64;
            pitch = pitch * (data_02136ba4[slide & 3] / 64) / 16;
        } else if (slide < 0) {
            slide = -slide;
            if (slide > 0x3ff) {
                slide = 0x3ff;
            }
            pitch = pitch / 64;
            pitch = pitch * (s32) ((u32) data_021281bc[slide >> 2] >> 6) / 16 / 64;
            pitch = pitch * (s32) ((u32) data_02127b7c[slide & 3] >> 6) / 16;
        }
        return pitch;
    }
    divisor = 0xda7600 - (s64) slide * (u32) pitch;
    if (divisor <= 0) {
        return 0x3fff800;
    }
    *(vu16 *) REG_DIVCNT    = 2;
    *(vu64 *) REG_DIV_NUMER = (u32) pitch * 0xda7600LL;
    *(vu64 *) REG_DIV_DENOM = divisor;
    while (*(vu16 *) REG_DIVCNT & 0x8000) {
    }
    return *(vs32 *) REG_DIV_RESULT;
}
