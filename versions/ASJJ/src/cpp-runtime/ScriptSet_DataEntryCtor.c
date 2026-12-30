#include "m2c.h"

/* Constructor of a data entry (+0xC) of a script set: pointer and type set to zero. */
void ScriptSet_DataEntryCtor(void *self) {
    M2C_FIELD(self, s32 *, 0) = 0;
    M2C_FIELD(self, s8 *, 4)  = 0;
}
