#include "m2c.h"

extern s32 data_02147f68;

/* Library function: tells whether game card access is enabled. */
s32 CARD_IsEnabled(void) {
    return data_02147f68;
}
