/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK Bg_ClearLayerWithTile(M2C_UNK, M2C_UNK);

/* Immediately clears the message banner of layer 1 if it is visible (+0x1C). */
void CHudDisplay_HideNotification(CHudDisplay *self) {
    if (self->notificationVisible == 0) {
        return;
    }
    Bg_ClearLayerWithTile(1, 0x30);
    self->notificationVisible = 0U;
}
