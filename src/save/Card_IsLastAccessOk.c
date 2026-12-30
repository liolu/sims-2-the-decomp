#include "m2c.h"

extern M2C_UNK gCardAccess;

/* Returns 1 if the last asynchronous access to the save memory succeeded (byte gCardAccess+0xC). */
u8 Card_IsLastAccessOk(void) {
    return M2C_FIELD(&gCardAccess, u8 *, 0xC);
}
