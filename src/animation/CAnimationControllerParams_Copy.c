/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK ControllerParams_Copy();

/* Copies a full set of animation parameters (0x3C bytes) from source to dest: sound, delays, actors, animation and
 * options. */
void *CAnimationControllerParams_Copy(void *dest, void *source) {
    volatile s32 tmp;
    s32 v;
    ControllerParams_Copy();
    *(u16 *) ((u8 *) dest + 0x30) = *(u16 *) ((u8 *) source + 0x30);
    *(u8 *) ((u8 *) dest + 0x32)  = *(u8 *) ((u8 *) source + 0x32);
    *(u8 *) ((u8 *) dest + 0x33)  = *(u8 *) ((u8 *) source + 0x33);
    *(u8 *) ((u8 *) dest + 0x34)  = *(u8 *) ((u8 *) source + 0x34);
    *(u8 *) ((u8 *) dest + 0x35)  = *(u8 *) ((u8 *) source + 0x35);
    *(s32 *) ((u8 *) dest + 0x1C) = *(s32 *) ((u8 *) source + 0x1C);
    *(s32 *) ((u8 *) dest + 0x10) = *(s32 *) ((u8 *) source + 0x10);
    *(s32 *) ((u8 *) dest + 0x14) = *(s32 *) ((u8 *) source + 0x14);
    *(s32 *) ((u8 *) dest + 0x18) = *(s32 *) ((u8 *) source + 0x18);
    *(u8 *) ((u8 *) dest + 0x3A)  = *(u8 *) ((u8 *) source + 0x3A);
    *(s32 *) ((u8 *) dest + 0x20) = *(s32 *) ((u8 *) source + 0x20);
    *(u8 *) ((u8 *) dest + 0x36)  = *(u8 *) ((u8 *) source + 0x36);
    *(u8 *) ((u8 *) dest + 0x37)  = *(u8 *) ((u8 *) source + 0x37);
    *(u8 *) ((u8 *) dest + 0x38)  = *(u8 *) ((u8 *) source + 0x38);
    *(s32 *) ((u8 *) dest + 0x24) = *(s32 *) ((u8 *) source + 0x24);
    *(s32 *) ((u8 *) dest + 0x28) = *(s32 *) ((u8 *) source + 0x28);
    v                             = *(s32 *) ((u8 *) source + 0x2C);
    tmp                           = v;
    *(s32 *) ((u8 *) dest + 0x2C) = v;
    *(u8 *) ((u8 *) dest + 0x39)  = *(u8 *) ((u8 *) source + 0x39);
    return dest;
}
