/* compiler: 2.0/sp1p5 -O1 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

/* Message 0x40 ends the social meeting; all other messages are ignored. */
s32 CSocialController_OnMessage(CSocialController *self, s32 message) {
    if (message == 0x40) {
        self->finished = 1;
        return 0;
    }
    return 0;
}
