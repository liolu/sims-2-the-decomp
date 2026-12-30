#include "m2c.h"

/* Constructor of a spawn group slot: actor and record set to zero. */
void ScriptGroup_EntryCtor(void *self) {
    M2C_FIELD(self, s32 *, 0) = 0;
    M2C_FIELD(self, s32 *, 4) = 0;
}
