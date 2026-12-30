/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 off;
    u16 len;
    s32 src;
} Ent;

extern s32 gScreen;
extern u32 data_021392e0[];
extern Ent data_021393d0[][16];

s32 RomBin_Get(s32 a);

/* Queues for the next VBlank the sprite palette fileId of rom.bin, at color firstColor, for colorCount colors. */
void Palette_QueueObjFile(s32 fileId, u16 firstColor, u16 colorCount) {
    s32 screen;
    u32 slot;
    s32 r                           = RomBin_Get(fileId);
    screen                          = gScreen;
    slot                            = data_021392e0[screen];
    data_021393d0[screen][slot].src = r;
    data_021393d0[screen][slot].off = firstColor;
    data_021393d0[screen][slot].len = colorCount;
    data_021392e0[screen]++;
}
