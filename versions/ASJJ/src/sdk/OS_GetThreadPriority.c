#include "m2c.h"

/* Library function: returns the priority of a thread. */
s32 OS_GetThreadPriority(void *thread) {
    return M2C_FIELD(thread, s32 *, 0x70);
}
