#include "m2c.h"

extern M2C_UNK gTpWork;

/* Library function (stylus): returns the index of the latest sample in auto sampling mode. */
u16 TP_GetLatestIndexInAuto(void) {
    return M2C_FIELD(&gTpWork, u16 *, 0xC);
}
