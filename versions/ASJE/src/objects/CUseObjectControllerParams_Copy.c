/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void ControllerParams_Copy(void *);

/* Copies the 0x58 bytes of use parameters from src into dst: position, object (+0x44), sounds, animations (+0x4C
 * to +0x54) and props (+0x48). */
void *CUseObjectControllerParams_Copy(u8 *dst, u8 *src) {
    s32 value;
    u16 prop;
    s32 i;
    volatile s32 scratch[5];

    ControllerParams_Copy(dst);
    value               = *(s32 *) (src + 16);
    scratch[2]          = value;
    *(s32 *) (dst + 16) = value;
    i                   = 0;
    value               = *(s32 *) (src + 20);
    scratch[3]          = value;
    *(s32 *) (dst + 20) = value;
    value               = *(s32 *) (src + 24);
    scratch[4]          = value;
    *(s32 *) (dst + 24) = value;
    value               = *(s32 *) (src + 28);
    scratch[0]          = value;
    *(s32 *) (dst + 28) = value;
    value               = *(s32 *) (src + 32);
    scratch[1]          = value;
    *(s32 *) (dst + 32) = value;
    *(u8 *) (dst + 37)  = *(u8 *) (src + 37);
    *(u8 *) (dst + 38)  = *(u8 *) (src + 38);
    *(u8 *) (dst + 39)  = *(u8 *) (src + 39);
    *(u8 *) (dst + 40)  = *(u8 *) (src + 40);
    *(u8 *) (dst + 41)  = *(u8 *) (src + 41);
    *(s8 *) (dst + 42)  = *(s8 *) (src + 42);
    *(s32 *) (dst + 44) = *(s32 *) (src + 44);
    *(s32 *) (dst + 48) = *(s32 *) (src + 48);
    *(u8 *) (dst + 52)  = *(u8 *) (src + 52);
    *(s8 *) (dst + 53)  = *(s8 *) (src + 53);
    *(u16 *) (dst + 54) = *(u16 *) (src + 54);
    *(s32 *) (dst + 68) = *(s32 *) (src + 68);
    *(u16 *) (dst + 56) = *(u16 *) (src + 56);
    *(u16 *) (dst + 58) = *(u16 *) (src + 58);
    *(u16 *) (dst + 60) = *(u16 *) (src + 60);
    *(u16 *) (dst + 62) = *(u16 *) (src + 62);
    *(u16 *) (dst + 64) = *(u16 *) (src + 64);
    *(u16 *) (dst + 76) = *(u16 *) (src + 76);
    *(u16 *) (dst + 78) = *(u16 *) (src + 78);
    *(u16 *) (dst + 80) = *(u16 *) (src + 80);
    *(u16 *) (dst + 82) = *(u16 *) (src + 82);
    *(u16 *) (dst + 84) = *(u16 *) (src + 84);
    *(u8 *) (dst + 86)  = *(u8 *) (src + 86);
    *(u8 *) (dst + 36)  = *(u8 *) (src + 36);
    *(u8 *) (dst + 87)  = *(u8 *) (src + 87);
    do {
        prop                    = ((u16 *) (src + 72))[i];
        ((u16 *) (dst + 72))[i] = prop;
        i += 1;
    } while (i < 2);
    return dst;
}
