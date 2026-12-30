/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct {
    u8 unk_00[0x78];
    s32 unk_78;
    u8 unk_7c[0xc];
    s32 unk_88;
    s32 unk_8c;
    s32 unk_90;
} Snd;

void SND_StartTimer(u32, u32, u32, u32);

/* Starts the hardware channel(s) of a Bink sound track together with its refill alarm. */
void BinkSound_StartChannels(Snd *track) {
    u32 channelMask = 1 << track->unk_88;

    if (track->unk_78 == 2) {
        channelMask |= 1 << track->unk_8c;
    }
    SND_StartTimer(channelMask, 0, 1 << track->unk_90, 0);
}
