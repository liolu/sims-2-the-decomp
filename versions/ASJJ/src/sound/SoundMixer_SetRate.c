/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct G {
    u8 pad0[0xc];
    u32 flags;
    u16 pad10;
    u16 cur;
    u8 pad14[0x646];
    u8 b65a;
    u8 b65b;
};
struct H {
    u8 pad0[0x58];
    u16 w58;
    u8 pad5a[8];
    u16 w62;
};
extern volatile struct G gSoundMixer;
extern volatile struct H gSoundDeclick;

void SND_WaitForFreeCommand(s32);
void SND_StopTimer(s32, s32, s32, s32);
void Music_UpdateTickLength(s32);
void SoundMixer_Start(void);

/* Changes the mixing rate (rate in Hz, 0x8000 by default): stops the output, recomputes the period and tempos,
 * then restarts it. */
void SoundMixer_SetRate(u32 rate) {
    s32 wasStopped;
    volatile u16 *p;
    volatile u32 *q;
    s32 channelMask, captureMask, alarmMask;

    if (rate == gSoundMixer.cur) {
        return;
    }
    if (gSoundMixer.flags & 4) {
        wasStopped = 1;
    } else {
        wasStopped = 0;
        if (gSoundMixer.flags & 4) {
        } else {
            SND_WaitForFreeCommand(1);
            captureMask = gSoundMixer.b65a;
            channelMask = gSoundDeclick.w58;
            alarmMask   = gSoundMixer.b65b;
            SND_StopTimer(channelMask, captureMask, alarmMask, wasStopped);
            *(volatile u16 *) 0x400010a = wasStopped;
            *(volatile u16 *) 0x400010e = wasStopped;
            gSoundMixer.flags |= 4;
        }
    }
    gSoundMixer.cur             = rate;
    p                           = (volatile u16 *) 0x4000280;
    *p                          = 0;
    *(volatile u32 *) 0x4000290 = 0xFFB0FF;
    q                           = (volatile u32 *) 0x4000298;
    q[0]                        = rate;
    q[1]                        = 0;
    while (*p & 0x8000) {
    }
    gSoundDeclick.w62 = (*(volatile u32 *) 0x40002a0 + 0x10) & ~0x1F;
    Music_UpdateTickLength(4);
    if (wasStopped) {
        return;
    }
    SoundMixer_Start();
}
