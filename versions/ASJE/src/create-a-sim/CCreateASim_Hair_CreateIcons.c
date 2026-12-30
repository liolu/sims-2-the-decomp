/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void *Mem_New(s32, s32, s32);
void *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(void *, s32);
void Oam_LoadPaletteSlot(s32, s32);
void CCreateASim_Hair_DrawStyles(u8 *);

/* Creates the eight icon sprites (hairstyle and accessory for four cells), places them in a 2x2 grid and shows the
 * first page. */
void CCreateASim_Hair_CreateIcons(CCreateASim_Hair *self) {
    volatile s32 tmp[12];
    s32 paletteSlot;
    s32 i;
    s32 t;
    u8 *sprite;
    void *alloc;

    paletteSlot = 3;
    i           = 0;
    do {
        alloc = Mem_New(0x74, 0, 4);
        if (alloc != NULL) {
            alloc = CActorSprite_CtorAlloc(alloc, 0);
        }
        ((u8 **) self)[4 + i] = alloc;
        if ((i & 1) != 0) {
            *(s32 *) (((u8 **) self)[4 + i] + 0x14) &= ~0xC00;
            CActorSprite_SetPaletteSlot(((u8 **) self)[4 + i], paletteSlot);
            paletteSlot++;
            *(s32 *) (((u8 **) self)[4 + i] + 4) &= ~1;
        } else {
            sprite                   = ((u8 **) self)[4 + i];
            *(s32 *) (sprite + 0x14) = (*(s32 *) (sprite + 0x14) & ~0xC00) | 0x400;
            CActorSprite_SetPaletteSlot(((u8 **) self)[4 + i], 2);
        }
        if (i < 4) {
            tmp[0]                                  = 0x3A000;
            tmp[6]                                  = 0x3A000;
            *(s32 *) (((u8 **) self)[4 + i] + 0x54) = 0x3A000;
            if (i < 2) {
                tmp[1]                                  = 0x5A000;
                tmp[7]                                  = 0x5A000;
                *(s32 *) (((u8 **) self)[4 + i] + 0x50) = 0x5A000;
            } else {
                tmp[2]                                  = 0x96000;
                tmp[8]                                  = 0x96000;
                *(s32 *) (((u8 **) self)[4 + i] + 0x50) = 0x96000;
            }
        } else {
            tmp[3]                                  = 0x7A000;
            tmp[9]                                  = 0x7A000;
            *(s32 *) (((u8 **) self)[4 + i] + 0x54) = 0x7A000;
            if (i < 6) {
                tmp[4]                                  = 0x5A000;
                tmp[10]                                 = 0x5A000;
                *(s32 *) (((u8 **) self)[4 + i] + 0x50) = 0x5A000;
            } else {
                tmp[5]                                  = 0x96000;
                tmp[11]                                 = 0x96000;
                *(s32 *) (((u8 **) self)[4 + i] + 0x50) = 0x96000;
            }
        }
        i++;
    } while (i < 8);
    Oam_LoadPaletteSlot(2, self->paletteBase);
    CCreateASim_Hair_DrawStyles(((u8 *) self));
}
