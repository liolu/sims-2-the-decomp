#include "m2c.h"

M2C_UNK Mem_AllocRaw(M2C_UNK, M2C_UNK, M2C_UNK);

/* Allocation callback given to the Bink player: allocates from heap 3. */
void Video_AllocCallback(M2C_UNK size) {
    Mem_AllocRaw(size, 3, 4);
}
