/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 flags;
    u8 a, b, c, d;
    s8 e, f, g, h;
    s16 i;
    s32 j, k;
    u16 l;
    u16 pad;
} Ent;
typedef struct {
    Ent e[12];
} Bank;

extern s32 gScreen;
extern s32 data_021392d0[];
extern Bank data_021394d0[];

s32 RomBin_Load(u16);

/* Adds a fade: firstColor first color, colorCount count, steps steps, delay delay, fadeFlags flags, fileId rom.bin
 * file, offset offset; returns the slot index. */
u8 Palette_AddFade(s8 firstColor, s16 colorCount, u8 steps, u8 delay, s32 fadeFlags, u16 fileId, s32 offset) {
    Ent *fade;
    s32 fileData;
    u32 stepByte, delayByte;
    s32 bank = gScreen;
    Bank *b  = &data_021394d0[bank];
    u8 i     = 0;

    do {
        if (!(b->e[i].flags & 1)) {
            data_021392d0[bank] = data_021392d0[bank] + 1;
            break;
        }
        i++;
    } while (i < 12);
    fade        = &data_021394d0[bank].e[i];
    fade->flags = fadeFlags;
    stepByte    = steps;
    fade->a     = stepByte;
    fade->b     = stepByte;
    delayByte   = delay;
    fade->c     = delayByte;
    fade->d     = delayByte;
    fade->e     = firstColor;
    fade->f     = firstColor + colorCount - 1;
    fade->i     = colorCount;
    fade->g     = 0;
    fade->h     = 0;
    fileData    = RomBin_Load(fileId);
    fileData += offset;
    fade->l = fileId;
    fade->j = fileData;
    fade->k = fileData;
    return i;
}
