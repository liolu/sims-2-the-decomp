#include "m2c.h"

typedef struct Func020682E4Obj {
    u8 unk_00[0x18E];
    u8 unk_18E;
} Func020682E4Obj;

/* Returns byte +0x18E of the phone (State+0x31BE): non-zero when a call is waiting; touching the button then opens
 * the conversation. */
u8 GPMenu_HasPendingCall(void *self) {
    Func020682E4Obj *obj = self;

    return obj->unk_18E;
}
