#include "engine.h"
#include "m2c.h"

s32 PMi_WriteRegister(M2C_UNK, M2C_UNK);

/* Sets the gain of the microphone amplifier: writes gainValue to register 3 of the power management chip. */
void PM_SetAmpGain(s32 gainValue) {
    PMi_WriteRegister(3, (s32) (u16) gainValue);
}
