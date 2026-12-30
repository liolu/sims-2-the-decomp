/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void MI_Copy64B(u8 *a, u8 *b);

/* Copies a complete 3D view (position, 5 matrices, planes, fields of view, rectangle) from source to dest; used to
 * send the camera view to the 3D engine. */
u8 *View3D_Copy(u8 *dest, u8 *source) {
    volatile s32 tmp[0x17];
    s32 v;

    v                      = *(s32 *) (source + 0x0);
    tmp[0x8]               = v;
    *(s32 *) (dest + 0x0)  = v;
    v                      = *(s32 *) (source + 0x4);
    tmp[0x9]               = v;
    *(s32 *) (dest + 0x4)  = v;
    v                      = *(s32 *) (source + 0x8);
    tmp[0xa]               = v;
    *(s32 *) (dest + 0x8)  = v;
    v                      = *(s32 *) (source + 0xc);
    tmp[0xb]               = v;
    *(s32 *) (dest + 0xc)  = v;
    v                      = *(s32 *) (source + 0x10);
    tmp[0xc]               = v;
    *(s32 *) (dest + 0x10) = v;
    v                      = *(s32 *) (source + 0x14);
    tmp[0xd]               = v;
    *(s32 *) (dest + 0x14) = v;
    v                      = *(s32 *) (source + 0x18);
    tmp[0xe]               = v;
    *(s32 *) (dest + 0x18) = v;
    v                      = *(s32 *) (source + 0x1c);
    tmp[0xf]               = v;
    *(s32 *) (dest + 0x1c) = v;
    v                      = *(s32 *) (source + 0x20);
    tmp[0x10]              = v;
    *(s32 *) (dest + 0x20) = v;
    v                      = *(s32 *) (source + 0x24);
    tmp[0x13]              = v;
    *(s32 *) (dest + 0x24) = v;
    v                      = *(s32 *) (source + 0x28);
    tmp[0x14]              = v;
    *(s32 *) (dest + 0x28) = v;
    v                      = *(s32 *) (source + 0x2c);
    tmp[0x15]              = v;
    *(s32 *) (dest + 0x2c) = v;
    MI_Copy64B(source + 0x30, dest + 0x30);
    MI_Copy64B(source + 0x70, dest + 0x70);
    MI_Copy64B(source + 0xb0, dest + 0xb0);
    MI_Copy64B(source + 0xf0, dest + 0xf0);
    MI_Copy64B(source + 0x130, dest + 0x130);
    v                       = *(s32 *) (source + 0x170);
    tmp[0x0]                = v;
    *(s32 *) (dest + 0x170) = v;
    v                       = *(s32 *) (source + 0x174);
    tmp[0x1]                = v;
    *(s32 *) (dest + 0x174) = v;
    v                       = *(s32 *) (source + 0x178);
    tmp[0x2]                = v;
    *(s32 *) (dest + 0x178) = v;
    v                       = *(s32 *) (source + 0x17c);
    tmp[0x3]                = v;
    *(s32 *) (dest + 0x17c) = v;
    v                       = *(s32 *) (source + 0x180);
    *(s32 *) (dest + 0x180) = v;
    v                       = *(s32 *) (source + 0x184);
    *(s32 *) (dest + 0x184) = v;
    v                       = *(s32 *) (source + 0x188);
    *(s32 *) (dest + 0x188) = v;
    v                       = *(s32 *) (source + 0x18c);
    *(s32 *) (dest + 0x18c) = v;
    v                       = *(s32 *) (source + 0x190);
    *(s32 *) (dest + 0x190) = v;
    v                       = *(s32 *) (source + 0x194);
    tmp[0x11]               = v;
    *(s32 *) (dest + 0x194) = v;
    v                       = *(s32 *) (source + 0x198);
    tmp[0x12]               = v;
    *(s32 *) (dest + 0x198) = v;
    v                       = *(s32 *) (source + 0x19c);
    tmp[0x4]                = v;
    *(s32 *) (dest + 0x19c) = v;
    v                       = *(s32 *) (source + 0x1a0);
    tmp[0x5]                = v;
    *(s32 *) (dest + 0x1a0) = v;
    v                       = *(s32 *) (source + 0x1a4);
    tmp[0x6]                = v;
    *(s32 *) (dest + 0x1a4) = v;
    v                       = *(s32 *) (source + 0x1a8);
    tmp[0x7]                = v;
    *(s32 *) (dest + 0x1a8) = v;
    dest[0x1ac]             = source[0x1ac];
    return dest;
}
