#include "m2c.h"

/* Switches the monitor to mode 2: it triggers after timer frames, stored at +0x1C. */
void CActorScriptVarMonitor_SetTimer(void *self, s16 timer) {
    M2C_FIELD(self, s8 *, 0x18)  = 2;
    M2C_FIELD(self, s16 *, 0x1C) = timer;
}
