/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0207355CObj {
    u8 unk_000[0x218];
    s32 unk_218[2];
} Func0207355CObj;

/* Returns 1 if room room is built (hotel bits +0x218, that is State+0x4410). */
s32 Hotel_IsRoomBuilt(s32 arg0, s32 room) {
    Func0207355CObj *obj = (Func0207355CObj *) arg0;
    s32 result;

    result = 1;
    if (!((1 << (room & 0x1F)) & obj->unk_218[room >> 5])) {
        result = 0;
    }
    return result;
}
