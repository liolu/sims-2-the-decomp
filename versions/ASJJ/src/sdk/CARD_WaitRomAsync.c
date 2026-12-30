#include "m2c.h"

M2C_UNK CARDi_WaitAsync();

/* Library function: waits for the asynchronous ROM read to finish. */
void CARD_WaitRomAsync(void) {
    CARDi_WaitAsync();
}
