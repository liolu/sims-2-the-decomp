/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
void ControllerParams_Copy(u8 *arg0);

/* Sets up the scale controller (type 0x47): copies actor (+0x10), start scale (+0x14), end scale (+0x20), duration
 * (+0x2C), reverse (+0x30) and options (+0x31, +0x32). */
void CScaleController_SetParams(CScaleController *self, u8 *params) {
    volatile u32 tmp[7];
    u32 v;
    ControllerParams_Copy((u8 *) self + 0x18);
    self->targetActor        = *(u32 *) (params + 0x10);
    v                        = *(u32 *) (params + 0x14);
    tmp[0]                   = v;
    self->startScaleX        = v;
    v                        = *(u32 *) (params + 0x18);
    tmp[1]                   = v;
    self->startScaleY        = v;
    v                        = *(u32 *) (params + 0x1C);
    tmp[2]                   = v;
    self->startScaleZ        = v;
    v                        = *(u32 *) (params + 0x20);
    tmp[3]                   = v;
    self->endScaleX          = v;
    v                        = *(u32 *) (params + 0x24);
    tmp[4]                   = v;
    self->endScaleY          = v;
    v                        = *(u32 *) (params + 0x28);
    tmp[5]                   = v;
    self->endScaleZ          = v;
    self->duration           = *(u32 *) (params + 0x2C);
    self->reversed           = params[0x30];
    self->disableInteraction = params[0x31];
    self->removeInteraction  = params[0x32];
}
