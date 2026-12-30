/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
void ControllerParams_Copy(void *p);

/* Sets up the weather controller (type 0x34): copies the transition speed (+0x10), target type (+0x14) and
 * wait-for-end flag (+0x18). */
void CWeatherController_SetParams(CWeatherController *self, u8 *params) {
    volatile s32 t;
    s32 speed;
    ControllerParams_Copy((u8 *) self + 0x18);
    speed            = *(s32 *) (params + 0x10);
    t                = speed;
    self->speed      = speed;
    self->targetType = *(s32 *) (params + 0x14);
    self->waitForEnd = *(u8 *) (params + 0x18);
}
