/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct E {
    u8 p0[0x48];
    s32 f48;
    u8 p4c[0x10];
    s32 f5c;
    u8 p1[0x17c - 0x60];
} E;
typedef struct C {
    u8 p0[0x8];
    u32 f8;
    u32 fc;
    u8 p10[0xf0 - 0x10];
    u8 fF0[0x10];
    s32 (*f100)(void *);
    u8 p104[0x18];
    s32 f11c;
    u8 p120[0x18];
    volatile u32 f138; // volatile: read buffer size, updated by the background IO
    volatile u32 f13c; // volatile: bytes buffered, updated by the background IO
    u8 p140[0x128];
    s32 f268;
    u8 p26c[0x7c];
    u32 f2e8;
    s32 f2ec;
    E *f2f0;
    u8 p2f4[0x4];
    s32 f2f8;
    u8 p2fc[0x2c];
    s32 f328;
    u8 p32c[0x4];
    s32 f330;
} C;

void Bink_SetTracksOnOff(C *, s32);
s32 RADTimerRead(void);
void Bink_ServiceSound(C *);
void Bink_RecordBlitTime(C *, s32);
void Bink_ReadFrameData(C *, u32);

/* Advances a Bink video to the next frame and starts reading it; after the last frame it goes back to the first
 * and restarts the sound. */
void BinkNextFrame(C *bink) {
    s32 restartSound;
    u32 i;
    u32 wantedBytes;

    restartSound = 0;
    if (bink == 0) {
        return;
    }
    bink->f11c = 1;
    bink->f2f8 = 0;
    bink->f11c = 0;
    for (i = 0; i < bink->f2e8; i++) {
        if (bink->f2f0[i].f5c != 0) {
            bink->f2f0[i].f5c = 0;
            if (bink->fc > 1 && (s32) bink->fc <= bink->f2f0[i].f48) {
                restartSound = 1;
            }
        }
    }
    if (restartSound) {
        bink->f2ec++;
        Bink_SetTracksOnOff(bink, 0);
        do {
            wantedBytes = bink->f138 * 29 / 32;
            if (bink->f13c >= wantedBytes) {
                break;
            }
        } while (bink->f100(bink->fF0) != 0);
        bink->f268 = 0;
        bink->f328 = 0;
        bink->f330 = 0;
        Bink_SetTracksOnOff(bink, 1);
    }
    bink->f11c = 1;
    if (bink->f2e8 != 0) {
        Bink_ServiceSound(bink);
    }
    Bink_RecordBlitTime(bink, RADTimerRead());
    Bink_ReadFrameData(bink, bink->fc >= bink->f8 ? 1 : bink->fc + 1);
    bink->f11c = 0;
}
