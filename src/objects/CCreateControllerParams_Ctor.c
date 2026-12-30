/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK ControllerParams_SetType(void *, s32);
M2C_UNK ControllerParams_Ctor(void *);

/* Constructor of the CCreateController parameters: type 0x29, object id 0x14B = none (+0x10), zero position
 * (+0x14), mode 0 (+0x24). */
void *CCreateControllerParams_Ctor(u8 *params) {
    volatile s32 tmp[5];
    s32 zeroY;
    s32 zeroZ;

    ControllerParams_Ctor(params);
    *(s32 *) (params + 0x14) = 0;
    *(s32 *) (params + 0x18) = 0;
    *(s32 *) (params + 0x1C) = 0;
    ControllerParams_SetType(params, 0x29);
    tmp[2]                   = 0;
    tmp[3]                   = 0;
    tmp[4]                   = 0;
    *(s32 *) (params + 0x14) = 0;
    zeroY                    = tmp[3];
    tmp[0]                   = zeroY;
    *(s32 *) (params + 0x18) = zeroY;
    zeroZ                    = tmp[4];
    tmp[1]                   = zeroZ;
    *(s32 *) (params + 0x1C) = zeroZ;
    *(s32 *) (params + 0x10) = 0x14B;
    *(s8 *) (params + 0x24)  = 0;
    return params;
}
