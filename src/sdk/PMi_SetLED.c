/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 PMi_SetLEDAsync(M2C_UNK, M2C_UNK *, s32 *);
M2C_UNK PMi_WaitBusy();
extern M2C_UNK PMi_DummyCallback;

/* Library function: sets the state of the power LED and waits. */
s32 PMi_SetLED(M2C_UNK status) {
    s32 sp0;
    s32 temp_r0;

    temp_r0 = PMi_SetLEDAsync(status, &PMi_DummyCallback, &sp0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    PMi_WaitBusy();
    return sp0;
}
