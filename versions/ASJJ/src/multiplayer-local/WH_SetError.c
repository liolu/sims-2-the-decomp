#include "m2c.h"

extern s32 gWhSysState;
extern s32 data_0213fcd4;

/* Records wireless error code errCode, unless the module is already in the error state (9). */
void WH_SetError(s32 errCode) {
    if (gWhSysState != 9) {
        data_0213fcd4 = errCode;
    }
}
