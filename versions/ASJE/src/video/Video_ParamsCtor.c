/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Fills the default playback parameters of a video: full screen, 256 x 192 pixels. */
void Video_ParamsCtor(void *params) {
    volatile s32 sp[16];

    *(s32 *) ((u8 *) params + 0x14) = 0;
    *(s32 *) ((u8 *) params + 0x18) = 0;
    *(s32 *) ((u8 *) params + 0x1C) = 0;
    *(s32 *) ((u8 *) params + 0x20) = 0;
    *(s32 *) ((u8 *) params + 0x24) = 0;
    *(s32 *) ((u8 *) params + 0x28) = 0;
    *(s32 *) ((u8 *) params + 0x2C) = 0;
    *(s32 *) ((u8 *) params + 0x30) = 0;
    *(s32 *) ((u8 *) params + 0x34) = 0;
    *(s32 *) ((u8 *) params + 0x38) = 0;
    *(s32 *) ((u8 *) params + 0x3C) = 0;
    *(s32 *) ((u8 *) params + 0x40) = 0;
    *(u8 *) ((u8 *) params + 0xD)   = 0;
    *(u8 *) ((u8 *) params + 0xE)   = 0;
    *(u8 *) ((u8 *) params + 0xF)   = 1;
    *(u8 *) ((u8 *) params + 0x10)  = 1;
    sp[0]                           = 0;
    sp[8]                           = 0;
    *(s32 *) ((u8 *) params + 0x14) = 0;
    sp[1]                           = 0;
    sp[9]                           = 0;
    *(s32 *) ((u8 *) params + 0x18) = 0;
    sp[2]                           = 0;
    sp[10]                          = 0;
    *(s32 *) ((u8 *) params + 0x20) = 0;
    sp[3]                           = 0;
    sp[11]                          = 0;
    *(s32 *) ((u8 *) params + 0x24) = 0;
    sp[4]                           = 0x100000;
    sp[12]                          = 0x100000;
    *(s32 *) ((u8 *) params + 0x2C) = 0x100000;
    sp[5]                           = 0xC0000;
    sp[13]                          = 0xC0000;
    *(s32 *) ((u8 *) params + 0x30) = 0xC0000;
    sp[6]                           = 0x100000;
    sp[14]                          = 0x100000;
    *(s32 *) ((u8 *) params + 0x38) = 0x100000;
    sp[7]                           = 0xC0000;
    sp[15]                          = 0xC0000;
    *(s32 *) ((u8 *) params + 0x3C) = 0xC0000;
}
