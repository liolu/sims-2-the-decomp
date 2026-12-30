/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020735A8Obj {
    u8 unk_000[0x210];
    s32 unk_210[2];
} Func020735A8Obj;

/* Returns 1 if room room is available for construction (hotel bits +0x210, that is State+0x4408). */
s32 Hotel_IsRoomUnlocked(s32 arg0, s32 room) {
    Func020735A8Obj *obj = (Func020735A8Obj *) arg0;
    s32 result;

    result = 1;
    if (!((1 << (room & 0x1F)) & obj->unk_210[room >> 5])) {
        result = 0;
    }
    return result;
}
