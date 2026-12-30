/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_ov014_0214b090;
u8 *Mem_New(s32 a, s32 b, s32 c);
u8 *CActorSprite_CtorAlloc(u8 *p, u16 i);
void CActorSprite_SetResource(u8 *p, u8 *v);

/* Opens the hotel page: creates its 5 icons in a column, one every 32 pixels, in front of the text lines. */
void CScreenHotel_Open(u8 *self) {
    volatile s32 tmp[3];
    s32 i;
    s32 iconY;
    u8 *sprite;
    u8 **slot;
    u8 **sl;
    u8 *b;

    i     = 0;
    iconY = 0x16;
    do {
        sprite = Mem_New(0x74, 0, 4);
        if (sprite != NULL) {
            sprite = CActorSprite_CtorAlloc(sprite, (u16) i);
        }
        sl                       = (u8 **) (self + (u32) i * 4);
        sl[4]                    = sprite;
        sprite                   = sl[4];
        *(s32 *) (sprite + 0x14) = (*(s32 *) (sprite + 0x14) & ~0xF000) | (((i + 1) & 15) << 12);
        tmp[0]                   = 0x37000;
        tmp[1]                   = iconY << 12;
        sprite                   = sl[4];
        {
            s32 *q = (s32 *) (sprite + 0x50);
            s32 v;
            q[0]   = 0x37000;
            v      = tmp[1];
            tmp[2] = v;
            q[1]   = v;
        }
        CActorSprite_SetResource(sl[4], (u8 *) ((s32 *) &data_ov014_0214b090)[i]);
        i += 1;
        iconY += 32;
    } while (i < 5);
}
