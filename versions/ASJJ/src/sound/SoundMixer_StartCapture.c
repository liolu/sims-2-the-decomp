/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Chan {
    u8 *ptr;
    s32 pos;
    u32 step;
    u8 regs[0x20];
    u8 active;
    u8 pad[3];
} Chan;

typedef struct G {
    u8 pad0[0xc];
    u32 flags0c;
    u8 pad1[0x4ec - 0x10];
    u32 flags;
    u8 mode;
    u8 pad2[0x51c - 0x4f1];
    Chan ch[2];
    u8 *buf;
    u32 size;
    u8 pad3[0x58e - 0x584];
    u8 vol;
    u8 pan;
    u8 pad4[0x65b - 0x590];
    u8 b65b;
} G;

typedef struct H {
    u8 pad[0x8c];
    u16 h;
} H;

extern G gSoundMixer;
extern H data_02142868;
extern u8 data_021366ac[];
extern u8 data_02142864[];
extern u8 data_02142858[];
extern u8 data_02142890[];
extern u8 data_021428c0[];

void SND_WaitForFreeCommand(s32);
void SND_StopTimer(u32, u32, u32, u32);
void Mem_Set(void *, s32, u32);
u8 *Mem_Copy(u8 *, u8 *, u32);
void SoundFilter_ComputeCoefs(u8 *);
void SND_SetupCapture(s32, s32, void *, u32, s32, s32, s32);
void SND_SetupChannelPcm(s32, s32, void *, s32, s32, s32, s32, s32, s32, s32);
void SND_SetupAlarm(s32, s32, s32, void *, s32);
void SND_StartTimer(u32, u32, u32, u32);
void SoundMixer_OnCaptureAlarm(void);

/* Starts both sound capture units and replays their buffers on channels 1 and 3, filtered if needed; does nothing
 * if no mode is selected. */
void SoundMixer_StartCapture(void) {
    s32 source;
    s32 alarmMask;
    s32 captureFormat;
    s32 pcmFormat;
    u32 mixFlags;
    u8 on;
    u32 div;
    u32 step;
    u32 period;
    s32 delay;
    u16 timer;

    alarmMask = 0;
    mixFlags  = gSoundMixer.flags;
    if (mixFlags == 0) {
        return;
    }
    if (!(mixFlags & 0x20)) {
        if (mixFlags != 0 && !(mixFlags & 0x20)) {
            SND_WaitForFreeCommand(1);
            SND_StopTimer(10, 3, 2, alarmMask);
            gSoundMixer.flags |= 0x20;
        }
    }
    Mem_Set(gSoundMixer.buf, 0, gSoundMixer.size * 2);
    if (gSoundMixer.mode != 7) {
        gSoundMixer.b65b |= 2;
        if (gSoundMixer.mode < 2) {
            Mem_Copy(data_02142864, data_021366ac + gSoundMixer.mode * 0x20, 0x20);
        } else if (gSoundMixer.mode < 7) {
            SoundFilter_ComputeCoefs(data_02142858);
        }
        mixFlags = gSoundMixer.flags;
        if (mixFlags & 0x10) {
            on                       = (mixFlags & 4) ? 1 : 0;
            div                      = (on == 1) ? 2 : 1;
            gSoundMixer.ch[0].active = on;
            gSoundMixer.ch[0].ptr    = gSoundMixer.buf;
            gSoundMixer.ch[0].pos    = 0;
            step                     = 0x1000 / div;
            gSoundMixer.ch[0].step   = step;
            Mem_Set(data_02142890, 0, 0x20);
            gSoundMixer.ch[1].active = on;
            gSoundMixer.ch[1].ptr    = gSoundMixer.buf + 0x1000;
            gSoundMixer.ch[1].pos    = 0;
            gSoundMixer.ch[1].step   = step;
            Mem_Set(data_021428c0, 0, 0x20);
        }
    } else {
        gSoundMixer.b65b &= ~2;
    }
    gSoundMixer.flags &= ~0x10;
    mixFlags = gSoundMixer.flags;
    if (mixFlags & 4) {
        captureFormat = 0;
        pcmFormat     = 1;
    } else {
        captureFormat = 1;
        pcmFormat     = 0;
    }
    switch (mixFlags & 3) {
        case 1:
            source = 1;
            break;
        case 2:
            source = 0;
            break;
    }
    SND_WaitForFreeCommand(6);
    SND_SetupCapture(0, captureFormat, gSoundMixer.buf, gSoundMixer.size >> 2, 1, source, source);
    SND_SetupChannelPcm(1, pcmFormat, gSoundMixer.buf, 1, 0, gSoundMixer.size >> 2, gSoundMixer.vol, 0, data_02142868.h,
                        gSoundMixer.pan);
    SND_SetupCapture(1, captureFormat, gSoundMixer.buf + 0x1000, gSoundMixer.size >> 2, 1, source, source);
    SND_SetupChannelPcm(3, pcmFormat, gSoundMixer.buf + 0x1000, 1, 0, gSoundMixer.size >> 2, gSoundMixer.vol, 0,
                        data_02142868.h, 0x7f - gSoundMixer.pan);
    if (gSoundMixer.mode != 7) {
        alarmMask = 2;
        period    = gSoundMixer.size >> 1;
        delay     = 0x20;
        if (gSoundMixer.flags & 4) {
            period = (s32) period >> 1;
            delay >>= 1;
        }
        timer = data_02142868.h;
        delay = delay * (timer >> 5) + timer;
        SND_SetupAlarm(1, delay, (s32) (timer * period) / 32, SoundMixer_OnCaptureAlarm, 0);
    }
    if (gSoundMixer.flags0c & 4) {
        return;
    }
    SND_StartTimer(10, 3, alarmMask, 0);
}
