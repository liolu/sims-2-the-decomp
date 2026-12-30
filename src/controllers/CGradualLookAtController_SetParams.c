/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
M2C_UNK ControllerParams_Copy(s32);

/* Configures the gradual look-at controller (type 0x10): copies aimed position (+0x10), animation (+0x1C), turn
 * step (+0x20), reverse flag (+0x24), aimed actor (+0x28) and turned actor (+0x2C). */
void CGradualLookAtController_SetParams(CGradualLookAtController *self, u8 *params) {
    volatile s32 tmp[5];
    s32 posX;
    s32 posY;
    s32 posZ;
    s32 step;

    ControllerParams_Copy((s32) ((u8 *) self + 0x18));
    posX              = *(s32 *) (params + 0x10);
    tmp[1]            = posX;
    self->targetX     = posX;
    posY              = *(s32 *) (params + 0x14);
    tmp[2]            = posY;
    self->targetY     = posY;
    posZ              = *(s32 *) (params + 0x18);
    tmp[3]            = posZ;
    self->targetZ     = posZ;
    self->turnAnim    = *(u16 *) (params + 0x1C);
    step              = *(s32 *) (params + 0x20);
    tmp[0]            = step;
    self->turnStep    = step;
    self->faceAway    = *(u8 *) (params + 0x24);
    self->targetActor = *(s32 *) (params + 0x28);
    self->turnedActor = *(s32 *) (params + 0x2C);
    self->snapAtEnd   = *(u8 *) (params + 0x25);
}
