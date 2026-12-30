/* compiler: 1.2/sp3 -O2,p */
#include "classes.h"
#include "m2c.h"

M2C_UNK SpriteGroup_SetFlag1();

/* Hides the eight hairstyle icons (+0x10) and the sprite group of the hair page. */
void CCreateASim_Hair_Close(CCreateASim_Hair *self) {
    s32 i;

    i = 0;
    do {
        s32 *icon = *(s32 **) ((u8 *) self + i * 4 + 16);
        i += 1;
        icon[1] &= ~1;
    } while (i < 8);
    SpriteGroup_SetFlag1((u8 *) &self->sprites, 0);
}
