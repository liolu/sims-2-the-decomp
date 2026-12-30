/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 PMi_WriteRegisterAsync(M2C_UNK, M2C_UNK, M2C_UNK *, s32 *);
M2C_UNK PMi_WaitBusy();
extern M2C_UNK PMi_DummyCallback;

/* Writes the value value into register regAddr of the power management chip through the ARM7 and waits for the
 * end; returns the result code. */
s32 PMi_WriteRegister(M2C_UNK regAddr, M2C_UNK value) {
    s32 sp0;
    s32 temp_r0;

    temp_r0 = PMi_WriteRegisterAsync(regAddr, value, &PMi_DummyCallback, &sp0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    PMi_WaitBusy();
    return sp0;
}
