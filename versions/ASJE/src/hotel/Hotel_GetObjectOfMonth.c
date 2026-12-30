#include "m2c.h"

/* Returns the object id stored at +0x31C for month month; used by the script that creates the console's object of
 * the month. */
u16 Hotel_GetObjectOfMonth(s32 hotel, s32 month) {
    return M2C_FIELD((hotel + (month * 2)), u16 *, 0x31C);
}
