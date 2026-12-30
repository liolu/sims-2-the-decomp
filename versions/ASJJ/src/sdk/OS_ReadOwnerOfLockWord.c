#include "m2c.h"

/* Library function: returns the owner id of a lock word. */
u16 OS_ReadOwnerOfLockWord(void *lockWord) {
    return M2C_FIELD(lockWord, u16 *, 4);
}
