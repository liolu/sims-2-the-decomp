#include "m2c.h"

M2C_UNK Mem_Alloc();

/* Game new[] operator: allocates oid bytes in the heap arg1 with the alignment arg2. */
void Mem_NewArray(void) {
    Mem_Alloc();
}
