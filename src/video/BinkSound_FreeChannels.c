/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct {
    u8 pad00[0x78];
    s32 unk78;
    u8 pad7C[0xC];
    s32 unk88;
    s32 unk8C;
    s32 unk90;
} Obj;

void SND_UnlockChannel(s32, s32);
extern s32 data_02142ec8;
extern s32 data_02142ecc;

/* Unlocks the channels of a Bink sound track and puts them, with the alarm, back into the free resource masks. */
// Declared as returning a value but never returns one: the target keeps r0 reserved.
s32 BinkSound_FreeChannels(Obj *track) {
    s32 alarm = track->unk90;
    s32 channel0;
    s32 channel1;

    if (alarm >= 0 && alarm <= 7) {
        data_02142ecc |= 1 << alarm;
    }
    channel0 = track->unk88;
    if (channel0 >= 0 && channel0 <= 15) {
        SND_UnlockChannel(1 << channel0, 0);
        data_02142ec8 |= 1 << channel0;
    }
    if (track->unk78 == 2) {
        channel1 = track->unk8C;
        if (channel1 >= 0 && channel1 <= 15) {
            SND_UnlockChannel(1 << channel1, 0);
            data_02142ec8 |= 1 << channel1;
        }
    }
}
