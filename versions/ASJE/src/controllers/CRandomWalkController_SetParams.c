/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
M2C_UNK ControllerParams_Copy(s32);

/* Configures the random stroll controller (type 0xA): copies the point (+0x10), stop distance (+0x1C), speed
 * (+0x20), per-character animations (+0x24) and pauses (+0x25). */
void CRandomWalkController_SetParams(CRandomWalkController *self, u8 *params) {
    volatile s32 tmp[5];
    s32 pointX;
    s32 pointY;
    s32 pointZ;
    s32 d;
    s32 e;

    ControllerParams_Copy((s32) ((u8 *) self + 0x18));
    pointX                  = *(s32 *) (params + 0x10);
    tmp[2]                  = pointX;
    self->destX             = pointX;
    pointY                  = *(s32 *) (params + 0x14);
    tmp[3]                  = pointY;
    self->destY             = pointY;
    pointZ                  = *(s32 *) (params + 0x18);
    tmp[4]                  = pointZ;
    self->destZ             = pointZ;
    d                       = *(s32 *) (params + 0x1C);
    tmp[0]                  = d;
    self->stopDistance      = d;
    e                       = *(s32 *) (params + 0x20);
    tmp[1]                  = e;
    self->speed             = e;
    self->unk_3E            = *(u8 *) (params + 0x26);
    self->useCharacterAnims = *(u8 *) (params + 0x24);
    self->pauseBetweenWalks = *(u8 *) (params + 0x25);
}
