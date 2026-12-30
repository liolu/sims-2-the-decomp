#include "m2c.h"

/* Library function: removes the memory block block from the list list. */
void *RemoveMBlock(void *list, void *block) {
    void *temp_r1;
    void *temp_r2;

    temp_r2 = M2C_FIELD(block, void **, 8);
    temp_r1 = M2C_FIELD(block, void **, 0xC);
    if (temp_r2 != NULL) {
        M2C_FIELD(temp_r2, void **, 0xC) = temp_r1;
    } else {
        M2C_FIELD(list, void **, 0) = temp_r1;
    }
    if (temp_r1 != NULL) {
        M2C_FIELD(temp_r1, void **, 8) = temp_r2;
    } else {
        M2C_FIELD(list, void **, 4) = temp_r2;
    }
    return temp_r2;
}
