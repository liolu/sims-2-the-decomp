#include "engine.h"
#include "m2c.h"

/* Returns byte +5 of the phone (State+0x303D): non-zero when the player owns the cell phone, which shows its
 * button. */
s32 GPMenu_HasCellPhone(s32 arg0) {
    return (s32) M2C_FIELD(arg0, u8 *, 5);
}
