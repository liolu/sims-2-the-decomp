/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 PMi_ReadRegisterAsync(M2C_UNK, M2C_UNK, M2C_UNK *, s32 *);
M2C_UNK PMi_WaitBusy();
extern M2C_UNK PMi_DummyCallback;

/* Library function: reads a power management register and waits. */
s32 PMi_ReadRegister(M2C_UNK regAddr, M2C_UNK buffer) {
    s32 sp0;
    s32 temp_r0;

    temp_r0 = PMi_ReadRegisterAsync(regAddr, buffer, &PMi_DummyCallback, &sp0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    PMi_WaitBusy();
    return sp0;
}
