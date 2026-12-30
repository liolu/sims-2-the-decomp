#include "m2c.h"

extern s16 gOsIrqThreadQueue;

/* Zeroes the queue of threads waiting for an interrupt (gOsIrqThreadQueue); called by OS_Init. */
void OS_InitIrqTable(void) {
    gOsIrqThreadQueue = 0;
}
