/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern "C" void ControllerParams_Copy(void *);

/* Configures the straight-line move controller (type 6): copies target point (+0x10), stop distance (+0x1C), speed
 * (+0x20), animation (+0x28) and teleport flag (+0x2A). */
extern "C" void CMoveToController_SetParams(u8 *self, u8 *params) {
    volatile s32 tmp[5];
    s32 v;
    ControllerParams_Copy(self + 0x18);
    v                                               = *(s32 *) (params + 0x10);
    tmp[2]                                          = v;
    ((CMoveToController *) self)->targetX           = v;
    v                                               = *(s32 *) (params + 0x14);
    tmp[3]                                          = v;
    ((CMoveToController *) self)->targetY           = v;
    v                                               = *(s32 *) (params + 0x18);
    tmp[4]                                          = v;
    ((CMoveToController *) self)->targetZ           = v;
    v                                               = *(s32 *) (params + 0x1c);
    tmp[0]                                          = v;
    ((CMoveToController *) self)->stopDistance      = v;
    v                                               = *(s32 *) (params + 0x20);
    tmp[1]                                          = v;
    ((CMoveToController *) self)->speed             = v;
    ((CMoveToController *) self)->keepAnim          = *(u8 *) (params + 0x26);
    ((CMoveToController *) self)->useCharacterAnims = *(u8 *) (params + 0x27);
    ((CMoveToController *) self)->walkAnim          = *(u16 *) (params + 0x28);
    ((CMoveToController *) self)->teleport          = *(u8 *) (params + 0x2a);
}
