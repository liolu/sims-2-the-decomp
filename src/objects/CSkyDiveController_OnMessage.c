/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK CSkyDiveController_StopRide(void *, M2C_UNK);
M2C_UNK CSkyDiveController_StartRide(void *, M2C_UNK);

/* Message 10: starts the flight if +0x2C is 0, otherwise stops it, and toggles that flag. */
s32 CSkyDiveController_OnMessage(CSkyDiveController *self, s32 message, M2C_UNK sim) {
    if (message != 0xA) {
        return 0;
    }
    if (self->isFlying == 0) {
        CSkyDiveController_StartRide(self, sim);
        self->isFlying = 1U;
    } else {
        CSkyDiveController_StopRide(self, sim);
        self->isFlying = 0U;
    }
    return 0;
}
