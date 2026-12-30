/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_KillByType(s32, M2C_UNK, M2C_UNK);
s32 CControllerManager_HasController(s32, M2C_UNK, void *);
M2C_UNK CControllerManager_SendMessage(s32, M2C_UNK, s8 *, M2C_UNK);

/* Message 2 ends the wait, except for type 9: stops the fixed gaze and sends message 5 with value 1. */
s32 CWaitForController_OnMessage(CWaitForController *self, s32 message) {
    s8 cancelled;

    if (message == 2) {
        if ((u16) self->type != 9) {
            if (CControllerManager_HasController((s32) self->actor + 0xE0, 4, self) != 0) {
                CControllerManager_KillByType((s32) self->actor + 0xE0, 4, 1);
            }
            cancelled = 1;
            CControllerManager_SendMessage((s32) self->actor + 0x128, 5, &cancelled, 2);
            self->finished = 1;
        }
        return 0;
    }
    return 0;
}
