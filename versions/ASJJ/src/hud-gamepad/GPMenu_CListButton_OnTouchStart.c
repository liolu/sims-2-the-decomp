/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Start of the touch in the goal list: calls the same handling as dragging, so it selects the touched line. */
void GPMenu_CListButton_OnTouchStart(void **self) {
    M2C_FIELD(*self, M2C_UNK(**)(), 0x18)(self);
}
