#include "globals.h"
#include "m2c.h"

/* Zeroes the queue of threads waiting for an interrupt (gOsIrqThreadQueue); called by OS_Init. */
void OS_InitIrqTable(void) {
    gOsIrqThreadQueue = 0;
}
