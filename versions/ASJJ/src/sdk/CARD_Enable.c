#include "m2c.h"

extern s32 data_02147bc8;

/* Library function: enables or disables game card access. */
void CARD_Enable(s32 enable) {
    data_02147bc8 = enable;
}
