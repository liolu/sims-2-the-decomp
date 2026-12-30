#include "m2c.h"

/* Library function: initializes a mutex. */
void OS_InitMutex(void *mutex) {
    M2C_FIELD(mutex, s16 *, 0) = 0;
    M2C_FIELD(mutex, s32 *, 4) = 0;
    M2C_FIELD(mutex, s32 *, 8) = 0;
}
