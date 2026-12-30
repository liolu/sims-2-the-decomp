/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct Func020db4b8Obj Func020db4b8Obj;
struct Func020db4b8Obj {
    u8 unk_00[0xAC];
    void (*unk_AC)(Func020db4b8Obj *);
};

/* Refill alarm of a Bink sound track: calls the mono or stereo fill function stored at +0xAC of the track. */
void BinkSound_OnAlarm(Func020db4b8Obj *track) {
    track->unk_AC(track);
}
