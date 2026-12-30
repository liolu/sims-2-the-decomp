/* compiler: 1.2/sp2p3 -O2 */
#include "classes.h"
#include "m2c.h"

M2C_UNK ControllerParams_Copy();

/* Sets up the attach-object controller (type 0x22): copies the two object ids (+0x10, u16), two already created
 * objects (+0x14), animation (+0x1C), loop (+0x1E) and holder (+0x20). */
void CAttachObjectController_SetParams(CAttachObjectController *self, void *params) {
    s32 object;
    s32 hand;
    void *slotBase;

    ControllerParams_Copy((u8 *) self + 0x18);
    hand = 0;
    do {
        M2C_FIELD(((u8 *) self + (hand * 2)), u16 *, 0x28) = (u16) M2C_FIELD((params + (hand * 2)), u16 *, 0x10);
        object                                             = M2C_FIELD((params + (hand * 4)), s32 *, 0x14);
        slotBase                                           = (u8 *) self + (hand * 4);
        hand += 1;
        M2C_FIELD(slotBase, s32 *, 0x2C) = object;
    } while (hand < 2);
    self->animId  = (u16) M2C_FIELD(params, u16 *, 0x1C);
    self->looping = (u8) M2C_FIELD(params, u8 *, 0x1E);
    self->holder  = (s32) M2C_FIELD(params, s32 *, 0x20);
}
