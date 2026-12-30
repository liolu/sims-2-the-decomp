#include "m2c.h"

M2C_UNK Mem_Free();

/* Free callback given to the Bink player: returns the block with Mem_Free. */
void Video_FreeCallback(void) {
    Mem_Free();
}
