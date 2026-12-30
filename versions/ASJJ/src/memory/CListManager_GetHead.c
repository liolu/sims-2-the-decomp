#include "classes.h"
#include "m2c.h"

/* Returns the first node (+4) of the list self, or zero if it is empty. */
s32 CListManager_GetHead(CListManager *self) {
    return self->head;
}
