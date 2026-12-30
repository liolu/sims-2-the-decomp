/* compiler: 2.0/sp1p5 -O1 */
#include "m2c.h"

typedef struct Func020271F8Obj {
    u8 unk_00[0x13];
    s8 unk_13;
} Func020271F8Obj;

/* Message 0x40 ends the social meeting; all other messages are ignored. */
s32 CSocialController_OnMessage(void *self, s32 message) {
    Func020271F8Obj *controller = self;

    if (message == 0x40) {
        controller->unk_13 = 1;
        return 0;
    }
    return 0;
}
