#include "m2c.h"

M2C_UNK WMi_StartParentEx(M2C_UNK, M2C_UNK);

/* Starts the console as host of the wireless game, with acknowledgement enabled; callback is the callback. */
void WM_StartParent(M2C_UNK callback) {
    WMi_StartParentEx(callback, 1);
}
