/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void ControllerParams_Ctor(u8 *p);
void ControllerParams_SetType(u8 *p, s32 v);

/* Constructor of the CAttachObjectController parameters: two ids 0x14B = none (+0x10), so the hands are emptied,
 * and animation 0x135 = none (+0x1C). */
u8 *CAttachObjectControllerParams_Ctor(u8 *params) {
    s32 i;
    s32 z;

    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x22);
    z = 0;
    for (i = 0; i < 2; i++) {
        ((u16 *) (params + 0x10))[i] = 0x14B;
        ((s32 *) (params + 0x14))[i] = z;
    }
    *(u16 *) (params + 0x1C) = 0x135;
    params[0x1E]             = z;
    *(s32 *) (params + 0x20) = z;
    return params;
}
