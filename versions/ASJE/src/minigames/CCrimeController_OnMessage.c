/* compiler: 2.0/sp1p5 -O1 */
#include "classes.h"
#include "m2c.h"

/* Message 0x13: copies byte *suspendFlag to +0x2D, which suspends player control during the minigame. */
s32 CCrimeController_OnMessage(CCrimeController *self, s32 message, u8 *suspendFlag) {
    if (message == 0x13) {
        self->suspended = *suspendFlag;
        return 0;
    }
    return 0;
}
