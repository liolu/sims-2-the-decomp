/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *buf;
    s32 x4;
    s32 x8;
    volatile s32 flags;
    u8 pad10[0x590 - 0x10];
    u8 x590;
    u8 pad591[0x5C0 - 0x591];
    s32 x5c0;
    u8 pad5c4[0x5F0 - 0x5C4];
    s32 x5f0;
    u8 pad5f4[0x65C - 0x5F4];
    s32 x65c;
} S848;

typedef struct {
    u8 pad[0x60];
    volatile s16 x60;
    u16 x62;
} SE48;

void Mem_Set(void *, s32, s32);
void SoundMixer_StartCapture(void);
void SND_SetupChannelPcm(s32, s32, void *, s32, s32, s32, s32, s32, s32, s32);
void SND_SetupAlarm(s32, s32, s32, void *, s32);
void SND_WaitForFreeCommand(s32);
extern S848 gSoundMixer;
extern u8 data_02142e10[];
extern u8 data_02142e40[];
extern SE48 gSoundDeclick;
void SoundMixer_StartTimers(void);

/* Starts the output if stopped: clears the buffers and prepares channels 0 (left) and 2 (right), the capture and
 * the start alarm. */
void SoundMixer_Start(void) {
    if (!(gSoundMixer.flags & 4)) {
        return;
    }
    Mem_Set(gSoundMixer.buf, 0, 0x2000);
    gSoundDeclick.x60 = 0x800;
    gSoundMixer.x4    = 0;
    gSoundMixer.x65c  = 0;
    gSoundMixer.flags |= 8;
    if (gSoundMixer.x590 != 7) {
        gSoundMixer.x5c0 = 0;
        Mem_Set(data_02142e10, 0, 0x20);
        gSoundMixer.x5f0 = 0;
        Mem_Set(data_02142e40, 0, 0x20);
    }
    SND_WaitForFreeCommand(7);
    SND_SetupChannelPcm(0, 1, gSoundMixer.buf, 1, 0, 0x400, 0x7F, 0, gSoundDeclick.x62, 0);
    SND_SetupChannelPcm(2, 1, gSoundMixer.buf + 0x1000, 1, 0, 0x400, 0x7F, 0, gSoundDeclick.x62, 0x7F);
    SoundMixer_StartCapture();
    SND_SetupAlarm(0, 0, 0, SoundMixer_StartTimers, 0);
}
