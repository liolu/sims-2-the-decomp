/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Func020db130Obj {
    u8 unk_00[0x64];
    s32 unk_64;
} Func020db130Obj;

/* Turns a Bink sound track on or off: stores onOff at +0x64 and returns it; at 0 the output is filled with
 * silence. */
s32 BinkSound_SetOnOff(Func020db130Obj *track, s32 onOff) {
    track->unk_64 = onOff;
    return track->unk_64;
}
