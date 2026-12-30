#include "m2c.h"

/* Library function: removes node from the doubly linked list list. */
void **DLExtract(void **list, void *node) {
    void **temp_r3;
    void *temp_r2;

    temp_r3 = M2C_FIELD(node, void ***, 4);
    if (temp_r3 != NULL) {
        *temp_r3 = M2C_FIELD(node, void **, 0);
    }
    temp_r2 = M2C_FIELD(node, void **, 0);
    if (temp_r2 == NULL) {
        return M2C_FIELD(node, void ***, 4);
    }
    M2C_FIELD(temp_r2, void ***, 4) = (void **) M2C_FIELD(node, void ***, 4);
    return list;
}
