#include "m2c.h"

M2C_UNK OSi_IrqCallback(M2C_UNK);

/* Library function: interrupt of timer 0. */
void OSi_IrqTimer0(void) {
    OSi_IrqCallback(4);
}
