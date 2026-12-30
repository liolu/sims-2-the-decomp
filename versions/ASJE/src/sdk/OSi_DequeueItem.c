#include "m2c.h"

/* Library function: removes a mutex from the list held by a thread. */
void OSi_DequeueItem(void *thread, void *mutex) {
    void *temp_r1;
    void *temp_r2;

    temp_r2 = M2C_FIELD(mutex, void **, 0x10);
    temp_r1 = M2C_FIELD(mutex, void **, 0xC);
    if (temp_r2 == NULL) {
        M2C_FIELD(thread, void **, 0x80) = temp_r1;
    } else {
        M2C_FIELD(temp_r2, void **, 0xC) = temp_r1;
    }
    if (temp_r1 == NULL) {
        M2C_FIELD(thread, void **, 0x7C) = temp_r2;
        return;
    }
    M2C_FIELD(temp_r1, void **, 0x10) = temp_r2;
}
