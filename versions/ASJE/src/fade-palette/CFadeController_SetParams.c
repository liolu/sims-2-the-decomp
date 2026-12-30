/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK ControllerParams_Copy(void *);

/* Sets up the fade controller (type 0x46): copies actor (+0x10), start (+0x14) and end (+0x18) opacity, duration
 * (+0x1C), reverse flag (+0x20) and options (+0x21 to +0x23). */
void CFadeController_SetParams(CFadeController *self, void *params) {
    volatile s32 tmp[3];
    s32 v;
    ControllerParams_Copy((u8 *) self + 0x18);
    self->target             = *(s32 *) ((u8 *) params + 0x10);
    v                        = *(s32 *) ((u8 *) params + 0x14);
    tmp[0]                   = v;
    self->startAlpha         = v;
    v                        = *(s32 *) ((u8 *) params + 0x18);
    tmp[1]                   = v;
    self->endAlpha           = v;
    v                        = *(s32 *) ((u8 *) params + 0x1C);
    self->duration           = v;
    self->reverse            = *(u8 *) ((u8 *) params + 0x20);
    self->disableInteraction = *(u8 *) ((u8 *) params + 0x21);
    self->removeInteraction  = *(u8 *) ((u8 *) params + 0x22);
    self->includeHeld        = *(u8 *) ((u8 *) params + 0x23);
}
