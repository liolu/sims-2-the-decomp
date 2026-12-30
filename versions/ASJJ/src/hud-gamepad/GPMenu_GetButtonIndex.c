#include "m2c.h"

/* Returns the button number (u16 at +0xA), given when the touch sprite is created. */
u16 GPMenu_GetButtonIndex(void *self) {
    return M2C_FIELD(self, u16 *, 0xA);
}
