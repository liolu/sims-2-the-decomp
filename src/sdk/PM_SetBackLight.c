/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 PM_SetBackLightAsync(M2C_UNK, M2C_UNK, M2C_UNK *, s32 *);
M2C_UNK PMi_WaitBusy();
extern M2C_UNK PMi_DummyCallback;

/* Library function: turns the screen backlights on or off. */
s32 PM_SetBackLight(M2C_UNK target, M2C_UNK enable) {
    s32 sp0;
    s32 temp_r0;

    temp_r0 = PM_SetBackLightAsync(target, enable, &PMi_DummyCallback, &sp0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    PMi_WaitBusy();
    return sp0;
}
