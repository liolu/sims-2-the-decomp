#include "m2c.h"

/* Constructor of a room spawn group: no slot, count set to zero. */
void ScriptGroup_Ctor(void *self) {
    M2C_FIELD(self, s32 *, 0) = 0;
    M2C_FIELD(self, s16 *, 6) = 0;
}
