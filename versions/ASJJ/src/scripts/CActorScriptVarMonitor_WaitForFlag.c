#include "m2c.h"

/* Switches the monitor to mode 1: it triggers when State flag number flagId (stored at +0x1C) becomes true. */
void CActorScriptVarMonitor_WaitForFlag(void *self, s16 flagId) {
    M2C_FIELD(self, s8 *, 0x18)  = 1;
    M2C_FIELD(self, s16 *, 0x1C) = flagId;
}
