/* compiler: 1.2/sp3 */
#include "m2c.h"

M2C_UNK BinkSound_StartChannels();

typedef struct Func020DB2D0Obj {
    u8 unk_00[0xA8];
    s32 unk_A8;
} Func020DB2D0Obj;

/* Called by Bink to ask whether the track accepts sound: starts the channels on the first call, then always
 * returns 0. */
s32 BinkSound_Ready(void *track) {
    Func020DB2D0Obj *obj = track;

    if (obj->unk_A8 == 0) {
        obj->unk_A8 = 1;
        BinkSound_StartChannels();
    }
    return 0;
}
