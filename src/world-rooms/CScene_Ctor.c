/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK CScene_Load(void *);
M2C_UNK MIi_CpuClear32(s32, void *, M2C_UNK);

extern u8 CScene_vtable;

/* Constructor of the scenery of room room: clears the six models and six wall groups, then loads the room. */
void *CScene_Ctor(CScene *self, s32 room) {
    volatile s32 zero[2];
    self->vtable        = &CScene_vtable;
    self->roomId        = room;
    self->collisionFile = 0;
    self->scripts       = 0;
    zero[0]             = 0;
    MIi_CpuClear32(zero[0], (u8 *) self + 8, 0x18);
    zero[1] = 0;
    MIi_CpuClear32(zero[1], (u8 *) self + 0x20, 0x18);
    CScene_Load(self);
    return self;
}
