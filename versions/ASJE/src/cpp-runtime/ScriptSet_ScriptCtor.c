#include "m2c.h"

/* Constructor of a script entry: pointers to the commands and the parameters set to zero. */
void ScriptSet_ScriptCtor(void *self) {
    M2C_FIELD(self, s32 *, 0) = 0;
    M2C_FIELD(self, s32 *, 4) = 0;
}
