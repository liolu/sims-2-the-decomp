/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK ControllerParams_Copy(void *);

/* Sets up the sound or music controller (type 0x2D): copies music (+0x10), sound (+0x12), jingle mode (+0x14),
 * position (+0x18) and the address where the sound handle is stored (+0x24). */
void CSFXController_SetParams(CSFXController *self, void *params) {
    volatile s32 tmp[3];
    s32 v;
    ControllerParams_Copy((u8 *) self + 0x18);
    self->soundId                            = *(u16 *) ((u8 *) params + 0x12);
    v                                        = *(s32 *) ((u8 *) params + 0x18);
    tmp[0]                                   = v;
    self->posX                               = v;
    v                                        = *(s32 *) ((u8 *) params + 0x1C);
    tmp[1]                                   = v;
    self->posY                               = v;
    v                                        = *(s32 *) ((u8 *) params + 0x20);
    tmp[2]                                   = v;
    self->posZ                               = v;
    *(s32 *) ((u8 *) ((void *) self) + 0x3C) = *(s32 *) ((u8 *) params + 0x24);
    self->musicId                            = *(u16 *) ((u8 *) params + 0x10);
    self->isJingle                           = *(u8 *) ((u8 *) params + 0x14);
}
