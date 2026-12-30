#include "m2c.h"

M2C_UNK OSi_IrqCallback(M2C_UNK);

/* Library function: interrupt of timer 2. */
void OSi_IrqTimer2(void) {
    OSi_IrqCallback(6);
}
