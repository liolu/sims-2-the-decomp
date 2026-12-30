#include "classes.h"
#include "m2c.h"

/* Base version of the unload: only marks the object as not loaded (+0x10) and returns 1. */
s32 CVRAMObject_Unload(CVRAMObject *self) {
    self->unk_10 = 0;
    return 1;
}
