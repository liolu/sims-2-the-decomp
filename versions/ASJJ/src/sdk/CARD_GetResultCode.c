#include "m2c.h"

extern s32 *gCardCommon;

/* Library function: returns the result code of the last game card operation. */
s32 CARD_GetResultCode(void) {
    return *gCardCommon;
}
