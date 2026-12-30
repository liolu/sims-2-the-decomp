#include "classes.h"
#include "m2c.h"

/* Parallel list node constructor: value and four links (+0 to +0x10) set to zero. */
void CListManagerParallel_NodeCtor(CListManagerParallel *self) {
    self->head   = 0;
    self->tail   = 0;
    self->vtable = 0;
    self->unk_C  = 0;
    self->unk_10 = 0;
}
