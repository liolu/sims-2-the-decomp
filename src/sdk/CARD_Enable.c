#include "globals.h"
#include "m2c.h"

/* Library function: enables or disables game card access. */
void CARD_Enable(s32 enable) {
    data_021480a8 = enable;
}
