#include "m2c.h"

M2C_UNK Mem_Alloc(M2C_UNK, M2C_UNK, M2C_UNK);

/* Allocates size bytes in heap 2 with an alignment of 4 (default new operator). */
void Mem_NewDefault(M2C_UNK size) {
    Mem_Alloc(size, 2, 4);
}
