/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Adds a value in parallel to an existing node, through the virtual function InsertParallel. */
void CListManagerParallel_AddParallel(CListManagerParallel *self, M2C_UNK value, M2C_UNK mode) {
    M2C_FIELD(self->vtable, M2C_UNK(**)(void *, M2C_UNK, s32, M2C_UNK), 0x44)(self, value, self->tail, mode);
}
