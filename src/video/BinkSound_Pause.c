/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Func020DB124Obj {
    u8 unk_00[0x84];
    s32 unk_84;
} Func020DB124Obj;

/* Stores the pause state (paused) of a Bink sound track at +0x84 and returns it; the track plays silence while it
 * is 1. */
s32 BinkSound_Pause(void *track, s32 paused) {
    Func020DB124Obj *obj = track;

    obj->unk_84 = paused;
    return obj->unk_84;
}
