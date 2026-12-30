#include "classes.h"
#include "m2c.h"

M2C_UNK ScriptSet_RunScript(s32);

/* Runs the script arg1 of the current script set of the room. */
void CScene_RunScript(CScene *self) {
    ScriptSet_RunScript(M2C_FIELD((void *) self->scripts, s32 *, 4) + 0x24);
}
