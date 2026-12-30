#include "classes.h"
#include "m2c.h"

/* Returns the number of elements (+0x2A) of the list self. */
u16 CListManager_GetCount(CListManager *self) {
    return self->count;
}
