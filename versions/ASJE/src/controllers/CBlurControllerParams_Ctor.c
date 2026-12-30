/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);

/* Prepares the parameters of controller 69 (blur): no target, zero offset and distance toward the camera of 6.0
 * (0x6000). */
void *CBlurControllerParams_Ctor(u8 *params) {
    volatile s32 tmp[8];
    s32 v;
    s32 w;

    ControllerParams_Ctor(params);
    *(s32 *) (params + 0x14) = 0;
    *(s32 *) (params + 0x18) = 0;
    *(s32 *) (params + 0x1C) = 0;
    ControllerParams_SetType(params, 0x45);
    *(s32 *) (params + 0x10) = 0;
    tmp[4]                   = 0;
    tmp[5]                   = 0;
    tmp[6]                   = 0;
    *(s32 *) (params + 0x14) = 0;
    v                        = tmp[5];
    tmp[2]                   = v;
    *(s32 *) (params + 0x18) = v;
    w                        = tmp[6];
    tmp[3]                   = w;
    *(s32 *) (params + 0x1C) = w;
    tmp[0]                   = 0x6000;
    tmp[1]                   = 0x6000;
    *(s32 *) (params + 0x20) = 0x6000;
    return params;
}
