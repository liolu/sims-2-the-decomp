#include "engine.h"
#include "m2c.h"

extern M2C_UNK gCardAccess;

/* Returns 1 if the last asynchronous access to the save memory succeeded (byte gCardAccess+0xC). */
s32 Card_IsLastAccessOk(void) {
    return (s32) M2C_FIELD(&gCardAccess, u8 *, 0xC);
}
