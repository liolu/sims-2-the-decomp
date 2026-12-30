/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

typedef struct {
    u16 flags;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u16 fa;
    u16 *fc;
    u16 *f10;
    u16 f14;
    u16 pad16;
} Fade;

typedef struct {
    u16 *p;
    u16 *q;
    u16 *r;
    u16 *s;
} T10;

extern s32 gScreen;
extern s32 data_021392d0[];
extern T10 gPalette[];
extern T10 data_021392f8[];

void RomBin_Unload(u16);
void Mem_Set(void *, s32, s32);

/* Advances a palette fade (0x18 bytes) by one step toward its target colors, then frees it or moves to the next
 * palette. */
void Palette_UpdateFade(Fade *fade) {
    s32 stepNow;
    u16 *current;
    u16 *wanted;
    u32 remaining;
    u16 s;
    u16 d;
    u8 steps;
    u16 dr;
    u16 dg;
    u16 db;
    u16 r;
    u16 g;
    u16 b;
    u16 flags;

    if (fade->flags & 0x20) {
        if (fade->f4-- == 0) {
            fade->f4 = fade->f5;
            stepNow  = 1;
        } else {
            stepNow = 0;
        }
    } else {
        stepNow = 1;
    }
    if (fade->f3 == 0) {
        if (fade->flags & 0x10) {
            fade->f9++;
            if (fade->f9 >= fade->f8) {
                fade->f9 = 0;
            }
            fade->f3  = fade->f2;
            fade->f10 = fade->fc + fade->f9 * 16;
            return;
        }
        fade->flags &= ~1;
        if (fade->f14 != 0xffff) {
            RomBin_Unload(fade->f14);
            fade->f14 = 0xffff;
        }
        Mem_Set(fade, 0, 0x18);
        fade->f14 = 0xffff;
        if (data_021392d0[gScreen] != 0) {
            data_021392d0[gScreen]--;
        }
        return;
    }
    if (stepNow == 0) {
        return;
    }
    flags = fade->flags;
    if (flags & 4) {
        current = data_021392f8[gScreen].p;
    } else {
        current = gPalette[gScreen].p;
    }
    current += fade->f6;
    if (flags & 8) {
        wanted = fade->f10 + (fade->f6 & 0xf);
    } else {
        wanted = fade->f10 + fade->f6;
    }
    for (remaining = fade->fa; remaining != 0; remaining--) {
        s = *wanted;
        d = *current;
        if (d != s) {
            steps    = fade->f3;
            dr       = d & 0x1f;
            r        = ((s & 0x1f) - dr) / steps + dr;
            dg       = (d & 0x3e0) >> 5;
            g        = (((s & 0x3e0) >> 5) - dg) / steps + dg;
            db       = (d & 0x7c00) >> 10;
            b        = (((s & 0x7c00) >> 10) - db) / steps + db;
            *current = (r & 0x1f) | ((g << 5) & 0x3e0) | ((b << 10) & 0x7c00);
        }
        current++;
        wanted++;
    }
    fade->flags |= 2;
    fade->f3--;
}
