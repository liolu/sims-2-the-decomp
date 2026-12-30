/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *buf;
    s32 x4;
    u8 *x8;
    volatile u32 flags;
    u8 b10;
    u8 b11;
    volatile u16 cur;
    u8 pad14[0x590 - 0x14];
    u8 b590;
    u8 pad591[0x634 - 0x591];
    u8 b634[0x20];
    u8 pad654[0x65a - 0x654];
    u8 b65a;
    u8 b65b;
    u8 pad65c[0x664 - 0x65c];
    u8 b664;
    u8 b665;
} G;

typedef struct {
    u8 pad0[0x54];
    volatile u16 w54;
    u8 pad56[2];
    volatile u16 w58;
    u8 pad5a[8];
    volatile u16 w62;
} H;

extern G gSoundMixer;
extern H gSoundDeclick;
extern u8 data_02142024[];
extern u8 data_021366ec[];
extern u8 gSoftwareVoices[];

void FS_InitFile(void *);
void FS_OpenFile(void *, void *);
void Music_InitPlayer(void);
void Mem_Set(void *, s32, s32);
void *Mem_AllocRaw(s32, s32, s32);
void SND_WaitForFreeCommand(s32);
void SND_SetMasterVolume(s32);
void SND_SetOutputSelector(s32, s32, s32, s32);
void SND_LockChannel(s32, s32);
void *Mem_Copy(void *, void *, u32);
void SND_StopTimer(s32, s32, s32, s32);
void Music_UpdateTickLength(s32);
void SoundMixer_Start(void);

static inline void SetRate(u32 arg0) {
    s32 flag;
    volatile u16 *p;
    volatile u32 *q;
    s32 x0, x1, x2;

    if (arg0 == gSoundMixer.cur) {
        return;
    }
    if (gSoundMixer.flags & 4) {
        flag = 1;
    } else {
        flag = 0;
        if (gSoundMixer.flags & 4) {
        } else {
            SND_WaitForFreeCommand(1);
            x1 = gSoundMixer.b65a;
            x0 = gSoundDeclick.w58;
            x2 = gSoundMixer.b65b;
            SND_StopTimer(x0, x1, x2, flag);
            *(volatile u16 *) 0x400010a = flag;
            *(volatile u16 *) 0x400010e = flag;
            gSoundMixer.flags |= 4;
        }
    }
    gSoundMixer.cur             = arg0;
    p                           = (volatile u16 *) 0x4000280;
    *p                          = 0;
    *(volatile u32 *) 0x4000290 = 0xFFB0FF;
    q                           = (volatile u32 *) 0x4000298;
    q[0]                        = arg0;
    q[1]                        = 0;
    while (*p & 0x8000) {
    }
    gSoundDeclick.w62 = (*(volatile u32 *) 0x40002a0 + 0x10) & ~0x1F;
    Music_UpdateTickLength(4);
    if (flag) {
        return;
    }
    SoundMixer_Start();
}

/* Opens SoundData.rom, allocates the mixer buffers and noise table, sets volumes to 0x7F, 16 voices and a rate of
 * 0x8000 Hz. */
void SoundMixer_Init(void) {
    s32 j;
    u8 *noiseTable;
    s32 i;
    u32 seed;
    u16 mask;

    FS_InitFile(data_02142024);
    FS_OpenFile(data_02142024, data_021366ec);
    Music_InitPlayer();
    Mem_Set(&gSoundMixer, 0, 0x668);
    Mem_Set(gSoftwareVoices, 0, 0x300);
    gSoundMixer.buf = Mem_AllocRaw(0x2000, 3, 4);
    noiseTable      = Mem_AllocRaw(0x368, 3, 4);
    gSoundMixer.x8  = noiseTable;
    gSoundMixer.x8  = (u8 *) (((u32) noiseTable + 0x1FF) & ~0x1FF);
    seed            = 0x69946CF3;
    for (i = 0; i < 0x168; i++) {
        seed              = seed * 0x10DCD + 0x12D687;
        gSoundMixer.x8[i] = seed & 0x3F;
    }
    gSoundDeclick.w58 = 5;
    mask              = gSoundDeclick.w58;
    gSoundMixer.b10   = 0x10;
    gSoundMixer.b11   = 0x10;
    gSoundMixer.b664  = 0x7F;
    gSoundMixer.b665  = 0x7F;
    gSoundMixer.b65a  = 0;
    gSoundMixer.b65b  = 1;
    gSoundDeclick.w54 = ~mask;
    gSoundMixer.b590  = 7;
    for (j = 0; j < 0x20; j++) {
        gSoundMixer.b634[j] = 3;
    }
    SND_WaitForFreeCommand(3);
    SND_SetMasterVolume(0x7F);
    SND_SetOutputSelector(0, 0, 0, 0);
    SND_LockChannel(0xFFFF, 0);
    Mem_Copy((void *) 0x2001104, (void *) 0x2001164, 0x30);
    gSoundMixer.flags = 7;
    SetRate(0x8000);
}
