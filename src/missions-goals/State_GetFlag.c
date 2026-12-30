/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02064644Obj {
    u8 unk_0000[0x4814];
    s32 unk_4814[1]; /* bit flags, 32 per word; real length unknown */
} Func02064644Obj;

/* Returns 1 if story flag flagId (0 to 0x57) is set in the bits at State+0x4814, otherwise 0; state = State. */
s32 State_GetFlag(s32 state, s32 flagId) {
    Func02064644Obj *self = (Func02064644Obj *) state;
    s32 isSet;

    isSet = 1;
    if (!((1 << (flagId & 0x1F)) & self->unk_4814[flagId >> 5])) {
        isSet = 0;
    }
    return isSet;
}
