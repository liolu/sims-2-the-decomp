#include "classes.h"
#include "m2c.h"

/* Returns 1 if the object is loaded in VRAM (byte +0x10 non-zero), otherwise 0. */
s32 CVRAMObject_IsLoaded(CVRAMObject *self) {
    if ((u8) self->unk_10 != 0) {
        return 1;
    }
    return 0;
}
