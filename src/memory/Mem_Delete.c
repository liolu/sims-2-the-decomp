/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Free();

/* Game delete operator: frees the object object if it is not null. */
void Mem_Delete(s32 object) {
    if (object == 0) {
        return;
    }
    Mem_Free();
}
