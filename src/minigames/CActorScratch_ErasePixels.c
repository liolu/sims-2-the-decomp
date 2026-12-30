/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 Sound_Play(s32);

typedef struct FuncOv01302149D70Obj {
    u8 unk_00[0x46];
    u16 tile;
    u8 unk_48[8];
    s32 x;
    s32 y;
    u8 unk_58[0x40];
    s32 count;
    u8 mask[32][32];
    s32 unk_49C;
    s32 unk_4A0;
    s32 unk_4A4;
    s32 snd;
} FuncOv01302149D70Obj;

/* Erases a 3x3 pixel square around screen point (x, y); below 0x155 remaining pixels out of 1024, the panel enters
 * state 2 and uncovers itself. */
void CActorScratch_ErasePixels(FuncOv01302149D70Obj *self, s32 x, s32 y) {
    s32 centerY;
    s32 centerX;
    s32 originY;
    s32 originX;
    s32 j;
    s32 i;

    centerY = self->y >> 12;
    centerX = self->x >> 12;
    j       = y - 1;
    originY = centerY - 16;
    originX = centerX - 16;
    for (; j <= y + 1; j++) {
        s32 maskY = j - originY;
        if (maskY >= 0 && maskY < 32) {
            for (i = x - 1; i <= x + 1; i++) {
                s32 maskX = i - originX;
                if (maskX >= 0 && maskX < 32) {
                    if (self->mask[maskY][maskX] != 0) {
                        u16 *tilePixels;
                        s32 column;
                        self->mask[maskY][maskX] = 0;
                        tilePixels               = (u16 *) (0x6600000 + ((self->tile + (maskY >> 3) * 4 + (maskX >> 3)) << 5));
                        column                   = maskX & 7;
                        tilePixels += (maskY & 7) * 2;
                        tilePixels[column >> 2] &= ~(0xF << ((column & 3) * 4));
                        if (self->snd == -1) {
                            self->snd = Sound_Play(5);
                        }
                        self->unk_4A4 = 8;
                        if (self->count-- < 0x155) {
                            self->unk_4A0 = 2;
                            self->unk_49C = 0x20;
                        }
                    }
                }
            }
        }
    }
}
