#include "m2c.h"

M2C_UNK OS_SpinWait(M2C_UNK);

/* Library function: short wait by a loop. */
void OSi_WaitByLoop(void) {
    OS_SpinWait(0x1000);
}
