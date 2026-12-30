/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
void ControllerParams_Copy(void *p);

/* Copies the common parameters and resets the flame: scale 1.0 at +0x2C, extinguish countdown +0x28 at -1. */
void CFlameController_SetParams(CFlameController *self) {
    volatile s32 tmp[2];
    ControllerParams_Copy((u8 *) self + 0x18);
    tmp[0]                = 0x1000;
    tmp[1]                = 0x1000;
    self->flameScale      = 0x1000;
    self->extinguishTimer = -1;
}
