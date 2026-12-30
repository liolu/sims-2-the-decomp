#include "m2c.h"

/* Returns the first byte of the phone (State+0x3038); when non-zero it starts animation 0x7A3 of the button,
 * probably an unread message. */
u8 GPMenu_GetPhoneByte0(u8 *self) {
    return *self;
}
