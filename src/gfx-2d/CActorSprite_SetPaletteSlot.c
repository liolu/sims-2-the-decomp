/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u32 gScreen;
extern u8 data_0213d570;
extern u8 data_0213d56c;

/* Forces palette slot palette (0 to 15) of sprite self; 0xFF changes nothing. */
void CActorSprite_SetPaletteSlot(u32 *self, u32 palette) {
    u32 t;
    u32 o1;
    u32 o2;
    volatile u8 *p;

    if (palette == 0xff) {
        return;
    }
    t = self[1] & 0x8000000;
    if (t != 0) {
        if (t != 0) {
            self[1] = self[1] & ~0x8000000;
            o2      = ((self[5] << 16) >> 28) * 12;
            o1      = gScreen * 0xc4;
            p       = (volatile u8 *) ((u8 *) &data_0213d570 + o1);
            if (*(u8 *) (o2 + (u32) p) != 0) {
                p[o2] = p[o2] - 1;
                if (p[o2] == 0) {
                    if ((((u8 *) &data_0213d570 + 1 + o1)[o2] & 2) == 0) {
                        *(u16 *) ((u8 *) &data_0213d56c + o1 + o2) = 0xff;
                    }
                }
            }
        }
    }
    self[5]         = (self[5] & ~0xf000) | ((palette & 0xf) << 12);
    p               = (volatile u8 *) ((u8 *) &data_0213d570 + gScreen * 0xc4);
    p[palette * 12] = p[palette * 12] + 1;
    self[1]         = self[1] | 0x8000000;
}
