/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Func020dc82cObj {
    u8 unk_000[0x264];
    s32 unk_264;
    u8 unk_268[0x34];
    s32 unk_29C;
} Func020dc82cObj;

/* Adds to the total +0x29C the time elapsed since the frame blit started (+0x264), then resets that start. */
void Bink_RecordBlitTime(void *bink, s32 now) {
    Func020dc82cObj *obj = bink;
    s32 blitStart;

    blitStart = obj->unk_264;
    if (blitStart == 0) {
        return;
    }
    obj->unk_29C = obj->unk_29C + (now - blitStart);
    obj->unk_264 = 0;
}
