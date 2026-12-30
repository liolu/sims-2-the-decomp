/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK TP_WaitBusy(M2C_UNK);
M2C_UNK TP_GetCalibratedResult(M2C_UNK);

/* Library function (stylus): waits for the sampling then returns the calibrated result. */
void TP_WaitCalibratedResult(M2C_UNK result) {
    TP_WaitBusy(1);
    TP_GetCalibratedResult(result);
}
