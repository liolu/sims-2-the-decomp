/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK GPMenu_CTabPockets_ReleaseItem(s32);

/* End of the drag of a visible pocket item: handles its drop on one of the two action buttons. */
void GPMenu_CPocketButton_OnTouchEnd(GPMenu_CPocketButton *self) {
    if ((self->flags & 1) != 1) {
        return;
    }
    GPMenu_CTabPockets_ReleaseItem(self->scale.x);
}
