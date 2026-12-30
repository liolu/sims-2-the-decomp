/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Sets the default parameters of controller 20: animations +0x4C = 4, +0x4E = 5, +0x54 = 6, empty sounds 0x2A0,
 * empty props 0x14B, null object +0x44. */
void *CUseObjectControllerParams_Ctor(void *params) {
    volatile s32 scratch[9];
    s32 propIndex;
    s32 value;
    u8 *t2;

    ControllerParams_Ctor();
    *(s32 *) ((u8 *) params + 0x10) = 0;
    *(s32 *) ((u8 *) params + 0x14) = 0;
    *(s32 *) ((u8 *) params + 0x18) = 0;
    ControllerParams_SetType(params, 0x14);
    scratch[6]                      = 0;
    scratch[7]                      = 0;
    scratch[8]                      = 0;
    *(s32 *) ((u8 *) params + 0x10) = 0;
    value                           = scratch[7];
    scratch[4]                      = value;
    *(s32 *) ((u8 *) params + 0x14) = value;
    value                           = scratch[8];
    scratch[5]                      = value;
    *(s32 *) ((u8 *) params + 0x18) = value;
    scratch[0]                      = 0xA000;
    scratch[2]                      = 0xA000;
    *(s32 *) ((u8 *) params + 0x1C) = 0xA000;
    scratch[1]                      = 0x4CC;
    scratch[3]                      = 0x4CC;
    *(s32 *) ((u8 *) params + 0x20) = 0x4CC;
    *(s8 *) ((u8 *) params + 0x25)  = 0;
    *(s8 *) ((u8 *) params + 0x26)  = 0;
    *(s8 *) ((u8 *) params + 0x27)  = 0;
    *(s8 *) ((u8 *) params + 0x28)  = 1;
    *(s8 *) ((u8 *) params + 0x29)  = 0;
    *(s8 *) ((u8 *) params + 0x2A)  = -1;
    *(s32 *) ((u8 *) params + 0x2C) = -1;
    *(s32 *) ((u8 *) params + 0x30) = 1;
    *(s8 *) ((u8 *) params + 0x34)  = 6;
    *(s8 *) ((u8 *) params + 0x35)  = -1;
    *(s16 *) ((u8 *) params + 0x36) = 0x14B;
    *(s32 *) ((u8 *) params + 0x44) = 0;
    *(s16 *) ((u8 *) params + 0x38) = 0;
    *(s16 *) ((u8 *) params + 0x3A) = 0;
    *(s16 *) ((u8 *) params + 0x3C) = 0x2A0;
    *(s16 *) ((u8 *) params + 0x3E) = 0x2A0;
    *(s16 *) ((u8 *) params + 0x40) = 0x2A0;
    *(s16 *) ((u8 *) params + 0x4C) = 4;
    *(s16 *) ((u8 *) params + 0x4E) = 5;
    *(s16 *) ((u8 *) params + 0x50) = 0x135;
    *(s16 *) ((u8 *) params + 0x52) = 0x135;
    *(s16 *) ((u8 *) params + 0x54) = 6;
    *(s8 *) ((u8 *) params + 0x56)  = 0;
    *(s8 *) ((u8 *) params + 0x24)  = 0;
    *(s8 *) ((u8 *) params + 0x57)  = 0;
    propIndex                       = 0;
    do {
        ((s16 *) ((u8 *) params + 0x48))[propIndex] = 0x14B;
        propIndex += 1;
    } while (propIndex < 2);
    return params;
}
