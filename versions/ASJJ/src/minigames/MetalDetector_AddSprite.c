/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK CActorSprite_SetFrame(void *, s32);
M2C_UNK CActorSprite_SetResource(void *, void *);
void *CActorSprite_CtorAlloc(void *, u16);
void *Mem_New(s32, s32, s32);
extern u8 data_ov009_0214bb8c[];

/* Stores the icon sprite in the next slot (+0x2C, counter +0x5C) and creates its copy with the same image at the
 * same place (+0x3C). */
void MetalDetector_AddSprite(MetalDetector *display, u8 *sprite) {
    volatile u32 tmp[3];
    u8 *src;
    u32 *p;
    u32 v0;
    u32 v1;

    *(u32 *) (sprite + 0x14) = (*(u32 *) (sprite + 0x14) & ~0xF000) | ((((display->spriteCount) + 1) & 0xF) << 12);
    *(u32 *) (sprite + 0x14) = *(u32 *) (sprite + 0x14) & ~0xC00;
    *(u32 *) (sprite + 0x10) = *(u32 *) (sprite + 0x10) & ~0xC00;
    CActorSprite_SetResource(sprite, data_ov009_0214bb8c + (display->spriteCount) * 8);
    *(u16 *) (sprite + 0x24) = 0xFFFF;
    *(u32 *) (sprite + 4)    = *(u32 *) (sprite + 4) | 1;
    CActorSprite_SetFrame(sprite, 0);
    *(u8 **) ((u8 *) display + (display->spriteCount) * 4 + 0x2C) = sprite;
    sprite                                                        = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, (u16) ((display->spriteCount) * 2 + 1));
    }
    *(u32 *) (sprite + 0x14) = (*(u32 *) (sprite + 0x14) & ~0xF000) | ((((display->spriteCount) + 1) & 0xF) << 12);
    *(u32 *) (sprite + 0x14) = *(u32 *) (sprite + 0x14) & ~0xC00;
    *(u32 *) (sprite + 0x10) = (*(u32 *) (sprite + 0x10) & ~0xC00) | 0x800;
    CActorSprite_SetResource(sprite, data_ov009_0214bb8c + (display->spriteCount) * 8);
    *(u16 *) (sprite + 0x24) = 0xFFFF;
    *(u32 *) (sprite + 4)    = *(u32 *) (sprite + 4) | 1;
    CActorSprite_SetFrame(sprite, 0);
    src                      = *(u8 **) ((u8 *) display + (display->spriteCount) * 4 + 0x2C);
    p                        = (u32 *) (src + 0x50);
    v0                       = p[0];
    tmp[0]                   = v0;
    *(u32 *) (sprite + 0x50) = v0;
    v1                       = p[1];
    tmp[1]                   = v1;
    *(u32 *) (sprite + 0x54) = v1;
    *(u8 **) ((u8 *) display + (display->spriteCount) * 4 + 0x3C) = sprite;
    display->spriteCount                                          = display->spriteCount + 1;
}
