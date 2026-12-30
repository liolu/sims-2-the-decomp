/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK gTpWork;

/* Library function (stylus): waits while any of the command flags commandMask is still pending. */
void TP_WaitBusy(s32 commandMask) {
    do {

    } while (M2C_FIELD(&gTpWork, volatile u16 *, 0x36) & commandMask);
}
