/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Free();

/* Frees an array allocated by Mem_NewArray (game delete[] operator); does nothing if array is null. */
void Mem_DeleteArray(s32 array) {
    if (array == 0) {
        return;
    }
    Mem_Free();
}
