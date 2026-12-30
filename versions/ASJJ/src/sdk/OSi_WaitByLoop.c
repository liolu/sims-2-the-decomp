#include "m2c.h"

M2C_UNK OS_SpinWait(s32);

/* Library function: short wait by a loop. */
void OSi_WaitByLoop(void) {
    OS_SpinWait(0x1000);
}
