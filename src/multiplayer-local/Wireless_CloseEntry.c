/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 WM_SetEntry(M2C_UNK, M2C_UNK);

/* Asks wireless to stop accepting new players (WM_SetEntry with 0); returns 1 if the request was sent. */
s32 Wireless_CloseEntry(M2C_UNK callback) {
    if (WM_SetEntry(0, callback) == 2) {
        return 1;
    }
    return 0;
}
