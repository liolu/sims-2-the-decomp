#include "classes.h"
#include "m2c.h"

/* List node constructor: value, next and previous set to zero. */
void CListManager_NodeCtor(CListManager *self) {
    self->head   = 0;
    self->tail   = 0;
    self->vtable = 0;
}
