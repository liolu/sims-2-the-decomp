/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

s32 CNotGoonCommanderController_ScareVictim(void *, M2C_UNK);

/* Reacts to message 5 (100-frame pause in +0x3C) and to message 0x24 (scare the victim); returns 0. */
s32 CNotGoonCommanderController_OnMessage(CNotGoonCommanderController *self, s32 message, M2C_UNK victim) {
    switch (message) {                                 /* irregular */
        case 5:
            self->pauseTimer = 0x64;
            return 0;
        case 36:
            return CNotGoonCommanderController_ScareVictim(self, victim);
        default:
            return 0;
    }
}
