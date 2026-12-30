#include "m2c.h"

/* Library function: adds a mutex at the end of the list held by a thread. */
void OSi_EnqueueTail(void *thread, void *mutex) {
    void *temp_r2;

    temp_r2 = M2C_FIELD(thread, void **, 0x80);
    if (temp_r2 == NULL) {
        M2C_FIELD(thread, void **, 0x7C) = mutex;
    } else {
        M2C_FIELD(temp_r2, void **, 0x10) = mutex;
    }
    M2C_FIELD(mutex, void **, 0xC)   = temp_r2;
    M2C_FIELD(mutex, s32 *, 0x10)    = 0;
    M2C_FIELD(thread, void **, 0x80) = mutex;
}
