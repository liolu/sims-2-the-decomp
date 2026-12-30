#include "m2c.h"

/* Constructor of a 12-byte entry of a script set: two pointers and a type set to zero. */
void ScriptSet_EntryCtor(void *self) {
    M2C_FIELD(self, s32 *, 0) = 0;
    M2C_FIELD(self, s32 *, 4) = 0;
    M2C_FIELD(self, s8 *, 8)  = 0;
}
