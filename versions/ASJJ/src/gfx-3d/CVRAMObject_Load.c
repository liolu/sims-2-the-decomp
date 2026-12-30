#include "classes.h"
#include "m2c.h"

/* Base version of the VRAM load: only marks the object as loaded (+0x10) and returns 1. */
s32 CVRAMObject_Load(CVRAMObject *self) {
    self->unk_10 = 1;
    return 1;
}
