/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Track Track;
struct Track {
    u8 pad00[0x18];
    s32 (*callback)(Track *, s32);
    u8 pad1C[0x10];
    s32 unk2C;
    u8 pad30[4];
    s32 unk34;
    s32 unk38;
    u8 pad3C[4];
    s32 unk40;
    u8 pad44[0x138];
};

typedef struct {
    u8 pad000[0xC];
    s32 unk00C;
    u8 pad010[0x258];
    s32 unk268;
    u8 pad26C[0x1C];
    s32 unk288;
    u8 pad28C[0x48];
    s32 unk2D4;
    u8 pad2D8[0x10];
    u32 count;
    u8 pad2EC[4];
    Track *tracks;
    u8 pad2F4[0x34];
    s32 unk328;
    u8 pad32C[4];
    s32 unk330;
} Player;

void BinkSound_PadBuffer(Track *);

/* Turns all sound tracks of a Bink video on (enable non-zero) or off and resets synchronisation. Returns 1 if a
 * track is active. */
s32 Bink_SetTracksOnOff(Player *bink, s32 enable) {
    s32 anyActive = 0;
    s32 isOn;
    u32 i;

    if (bink != 0) {
        for (i = 0; i < bink->count; i++) {
            if (bink->tracks[i].callback != 0) {
                isOn = bink->tracks[i].callback(&bink->tracks[i], enable ? 1 : 0);
                if (isOn != 0) {
                    anyActive = 1;
                }
                if (isOn == 0 && bink->unk288 != 0) {
                    bink->tracks[i].unk34 = bink->tracks[i].unk2C;
                    bink->tracks[i].unk38 = bink->tracks[i].unk2C;
                    bink->tracks[i].unk40 = 0;
                    if (bink->unk00C != 1 || bink->unk2D4 == bink->unk00C) {
                        BinkSound_PadBuffer(&bink->tracks[i]);
                    }
                    bink->unk288 = 0;
                } else if (isOn != 0 && bink->unk288 == 0) {
                    bink->unk288 = 1;
                    bink->unk268 = 0;
                    bink->unk328 = 0;
                    bink->unk330 = 0;
                }
            }
        }
    }
    return anyActive;
}
