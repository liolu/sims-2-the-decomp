/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

extern M2C_UNK CListManager_vtable;

/* Base constructor of CListManager, with 20 nodes per block, called by the derived classes. */
void CListManager_Ctor(CListManager *self) {
    self->vtable                         = &CListManager_vtable;
    self->tail                           = 0;
    M2C_FIELD(((void *) self), s32 *, 4) = (s32) M2C_FIELD(((void *) self), s32 *, 8);
    self->capacity                       = 0;
    self->count                          = 0;
    self->unk_2E                         = 0;
    self->blockCount                     = 0;
    self->heapId                         = 2;
    self->unk_2C                         = 0;
    self->blockSize                      = 0x14;
}
