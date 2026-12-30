#include "classes.h"
#include "m2c.h"

/* Returns the last node (+8) of the list self, or zero if it is empty. */
s32 CListManager_GetTail(CListManager *self) {
    return self->tail;
}
