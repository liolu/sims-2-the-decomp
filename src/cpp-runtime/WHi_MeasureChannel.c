/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK WM_MeasureChannel(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);

/* Library function: measures the usage of a wireless channel. */
void WHi_MeasureChannel(M2C_UNK arg0, M2C_UNK arg1) {
    WM_MeasureChannel(arg0, 3, 0x11, arg1, 0x1E);
}
