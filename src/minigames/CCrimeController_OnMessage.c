/* compiler: 2.0/sp1p5 -O1 */
#include "m2c.h"

typedef struct Func02036330Obj {
    u8 unk_00[0x2D];
    u8 unk_2D;
} Func02036330Obj;

/* Message 0x13: copies byte *suspendFlag to +0x2D, which suspends player control during the minigame. */
s32 CCrimeController_OnMessage(void *self, s32 message, u8 *suspendFlag) {
    Func02036330Obj *obj = self;

    if (message == 0x13) {
        obj->unk_2D = *suspendFlag;
        return 0;
    }
    return 0;
}
