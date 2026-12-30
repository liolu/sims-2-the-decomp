/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK ControllerParams_Copy();

/* Copies a full set of wait parameters (0x48 bytes) from src to dest: target, duration, animations, keys and
 * sounds. */
void *CWaitForControllerParams_Copy(void *dest, void *src) {
    volatile s32 tmp;
    s32 v;
    ControllerParams_Copy();
    *(s32 *) ((u8 *) dest + 0x10) = *(s32 *) ((u8 *) src + 0x10);
    *(s32 *) ((u8 *) dest + 0x14) = *(s32 *) ((u8 *) src + 0x14);
    *(s32 *) ((u8 *) dest + 0x18) = *(s32 *) ((u8 *) src + 0x18);
    *(u16 *) ((u8 *) dest + 0x1C) = *(u16 *) ((u8 *) src + 0x1C);
    *(s8 *) ((u8 *) dest + 0x1E)  = *(s8 *) ((u8 *) src + 0x1E);
    v                             = *(s32 *) ((u8 *) src + 0x20);
    tmp                           = v;
    *(s32 *) ((u8 *) dest + 0x20) = v;
    *(s32 *) ((u8 *) dest + 0x24) = *(s32 *) ((u8 *) src + 0x24);
    *(s32 *) ((u8 *) dest + 0x28) = *(s32 *) ((u8 *) src + 0x28);
    *(s32 *) ((u8 *) dest + 0x2C) = *(s32 *) ((u8 *) src + 0x2C);
    *(u16 *) ((u8 *) dest + 0x30) = *(u16 *) ((u8 *) src + 0x30);
    *(u16 *) ((u8 *) dest + 0x32) = *(u16 *) ((u8 *) src + 0x32);
    *(u16 *) ((u8 *) dest + 0x34) = *(u16 *) ((u8 *) src + 0x34);
    *(u8 *) ((u8 *) dest + 0x36)  = *(u8 *) ((u8 *) src + 0x36);
    *(u8 *) ((u8 *) dest + 0x37)  = *(u8 *) ((u8 *) src + 0x37);
    *(u8 *) ((u8 *) dest + 0x38)  = *(u8 *) ((u8 *) src + 0x38);
    *(s32 *) ((u8 *) dest + 0x3C) = *(s32 *) ((u8 *) src + 0x3C);
    *(s32 *) ((u8 *) dest + 0x40) = *(s32 *) ((u8 *) src + 0x40);
    *(s32 *) ((u8 *) dest + 0x44) = *(s32 *) ((u8 *) src + 0x44);
    return dest;
}
