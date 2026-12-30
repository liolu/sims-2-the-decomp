/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor();

/* Constructor of CWeatherController parameters: transition speed 1.0 (+0x10), type 0 (+0x14) and no waiting for
 * the end (+0x18). */
void *CWeatherControllerParams_Ctor(void *params) {
    volatile s32 tmp[2];

    ControllerParams_Ctor();
    ControllerParams_SetType(params, 0x34);
    tmp[0]                          = 0x1000;
    tmp[1]                          = 0x1000;
    *(s32 *) ((u8 *) params + 0x10) = 0x1000;
    *(s32 *) ((u8 *) params + 0x14) = 0;
    *(u8 *) ((u8 *) params + 0x18)  = 0;
    return params;
}
