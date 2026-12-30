/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
M2C_UNK ControllerParams_Copy(s32);

/* Sets up the creation controller: copies object id (+0x10), position (+0x14), grid entry id, x, y, direction
 * (+0x20 to +0x23) and mode (+0x24). */
void CCreateController_SetParams(CCreateController *self, u8 *params) {
    volatile s32 posCopy[3];
    s32 posX;
    s32 posY;
    s32 posZ;

    ControllerParams_Copy((s32) ((u8 *) self + 0x18));
    posX              = *(s32 *) (params + 0x14);
    posCopy[0]        = posX;
    self->posX        = posX;
    posY              = *(s32 *) (params + 0x18);
    posCopy[1]        = posY;
    self->posY        = posY;
    posZ              = *(s32 *) (params + 0x1C);
    posCopy[2]        = posZ;
    self->posZ        = posZ;
    self->objectId    = *(s32 *) (params + 0x10);
    self->gridEntryId = *(u8 *) (params + 0x20);
    self->gridX       = *(u8 *) (params + 0x21);
    self->gridY       = *(u8 *) (params + 0x22);
    self->gridDir     = *(u8 *) (params + 0x23);
    self->addToRoom   = *(u8 *) (params + 0x24);
}
