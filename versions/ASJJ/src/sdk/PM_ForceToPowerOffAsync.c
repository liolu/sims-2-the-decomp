#include "m2c.h"

M2C_UNK PM_SendUtilityCommandAsync(M2C_UNK, M2C_UNK, M2C_UNK);

/* Library function: asks for the console to be turned off. */
void PM_ForceToPowerOffAsync(M2C_UNK callback, M2C_UNK callbackArg) {
    PM_SendUtilityCommandAsync(0xE, callback, callbackArg);
}
