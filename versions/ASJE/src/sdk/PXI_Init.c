#include "m2c.h"

M2C_UNK PXI_InitFifo();

/* Library function: initializes the communication between the two processors. */
void PXI_Init(void) {
    PXI_InitFifo();
}
