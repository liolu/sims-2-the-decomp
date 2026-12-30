#include "engine.h"
#include "m2c.h"

s32 PMi_WriteRegister(M2C_UNK, M2C_UNK);

/* Turns the microphone amplifier on or off: writes enable to register 2 of the power management chip. */
void PM_SetAmp(s32 enable) {
    PMi_WriteRegister(2, (s32) (u16) enable);
}
