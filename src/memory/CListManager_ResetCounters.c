/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

/* Resets head, tail, reserve and counters of the list self to zero. */
void CListManager_ResetCounters(CListManager *self) {
    self->tail                           = 0;
    M2C_FIELD(((void *) self), s32 *, 4) = (s32) M2C_FIELD(((void *) self), s32 *, 8);
    self->capacity                       = 0;
    self->count                          = 0;
    self->unk_2E                         = 0;
    self->blockCount                     = 0;
    self->heapId                         = 2;
}
