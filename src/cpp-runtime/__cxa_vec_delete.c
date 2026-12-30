/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_DeleteArray();
M2C_UNK __cxa_vec_dtor();

/* MSL C++ runtime function: destroys and frees a C++ array. */
void __cxa_vec_delete(void *array, M2C_UNK elemSize, s32 padding, s32 destructor) {
    if (array == NULL) {
        return;
    }
    if (destructor != 0) {
        __cxa_vec_dtor(array, M2C_FIELD(array, s32 *, -4), elemSize);
    }
    Mem_DeleteArray(array - padding);
}
