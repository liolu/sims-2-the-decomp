#include "m2c.h"

M2C_UNK OSi_IrqCallback(M2C_UNK);

/* Library function: interrupt of timer 1. */
void OSi_IrqTimer1(void) {
    OSi_IrqCallback(5);
}
