#include "m2c.h"

/* State 4 of the title screen: resets the current choice +0x26 to -1; no transition to this state appears in the
 * other functions of the module. */
void CTitleSceenMenu_ClearSelection(void *self) {
    M2C_FIELD(self, s8 *, 0x26) = 0xFF;
}
