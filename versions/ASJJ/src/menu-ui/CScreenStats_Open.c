/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_ov014_0214b06c[];

u8 *Mem_New(s32 arg0, s32 arg1, s32 arg2);
u8 *CActorSprite_CtorAlloc(u8 *arg0, u16 arg1);
void CActorSprite_SetResource(u8 *arg0, s32 arg1);

/* Opens the game statistics page: creates its 4 icons in a column, every 40 pixels, left of the text lines. */
void CScreenStats_Open(u8 *self) {
    volatile s32 tmp[3];
    s32 i;
    s32 iconY;
    u8 *slot;
    u8 *q;
    u8 *sprite;
    s32 *pos;
    s32 t;

    i     = 0;
    iconY = 24;
    for (; i < 4; i++) {
        sprite = Mem_New(116, 0, 4);
        if (sprite != 0) {
            sprite = CActorSprite_CtorAlloc(sprite, (u16) i);
        }
        slot                 = self + (u32) i * 4;
        *(u8 **) (slot + 16) = sprite;
        q                    = *(u8 **) (slot + 16);
        *(u32 *) (q + 20)    = (*(u32 *) (q + 20) & ~0xF000) | (((i + 1) & 15) << 12);
        q                    = *(u8 **) (slot + 16);
        *(u32 *) (q + 20)    = (*(u32 *) (q + 20) & ~0xC00) | 0x400;
        tmp[0]               = 0x12000;
        tmp[1]               = iconY << 12;
        q                    = *(u8 **) (slot + 16);
        pos                  = (s32 *) (q + 0x50);
        *pos                 = 0x12000;
        t                    = tmp[1];
        tmp[2]               = t;
        pos[1]               = t;
        CActorSprite_SetResource(*(u8 **) (slot + 16), data_ov014_0214b06c[i]);
        iconY += 40;
    }
}
