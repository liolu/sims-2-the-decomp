#include "m2c.h"

typedef struct Func02073580Obj {
    u8 unk_00[0x210];
    s32 unk_210[1];
} Func02073580Obj;

/* Makes room room available or not for construction (hotel bits +0x210, that is State+0x4408). */
void Hotel_SetRoomUnlocked(s32 arg0, s32 room, s32 unlocked) {
    Func02073580Obj *p;
    s32 bit;
    p                     = (Func02073580Obj *) arg0;
    bit                   = room & 0x1F;
    p->unk_210[room >> 5] = (~(1 << bit) & p->unk_210[room >> 5]) | (unlocked << bit);
}
