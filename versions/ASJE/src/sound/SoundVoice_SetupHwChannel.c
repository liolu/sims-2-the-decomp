/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

typedef struct {
    s32 p;
    u8 pad4;
    u8 flags;
    s8 vol;
    u8 pad7;
    u16 id;
    u8 ch;
    u8 b0 : 1;
    u8 state : 6;
    u8 b7 : 1;
    u32 len;
    u32 loopStart;
    u32 loopLen;
    s32 timer;
    u8 rest[0x44 - 0x1c];
} Ent;

typedef struct {
    u8 pad[0x12];
    u16 x12;
} Cfg;

typedef struct {
    s32 x0;
    u8 pad[0x14];
} Chn;

extern Ent gSoundVoiceSlots[];
extern Cfg gSoundMixer;
extern Chn data_02142410[];

void SND_WaitForFreeCommand(s32);
void SND_SetupChannelPcm(s32, s32, s32, s32, u32, u32, s32, s32, s32, s32);
void SoundVoice_UpdateVolumePan(u32);
void SND_SetChannelTimer(s32, s32);

static inline void SetDiv64_32(s64 num, u32 den) {
    *(volatile u16 *) 0x04000280 = 2;
    *(volatile s64 *) 0x04000290 = num;
    *(volatile u64 *) 0x04000298 = den;
}

static inline s32 GetDiv32(void) {
    while (*(volatile u16 *) 0x04000280 & 0x8000) {
    }
    return *(volatile s32 *) 0x040002A0;
}

/* Prepares the hardware channel of effect handle: PCM8, PCM16 or ADPCM format, loop, volume, panning and
 * frequency. */
void SoundVoice_SetupHwChannel(u32 handle) {
    u8 sampleFlags;
    u32 len;
    u32 start;
    u32 end;
    s32 repeatMode;
    s32 fmt;
    s32 frequency;
    Ent *voice;

    voice       = &gSoundVoiceSlots[handle & 0xFF];
    sampleFlags = voice->flags;
    if (sampleFlags & 0x10) {
        len        = voice->loopLen;
        start      = voice->loopStart;
        repeatMode = 1;
    } else {
        len        = voice->len;
        repeatMode = 2;
        start      = 0;
    }
    if (sampleFlags & 8) {
        start >>= 3;
        end = (len + 7) >> 3;
        fmt = 2;
    } else if (!(sampleFlags & 2)) {
        start >>= 2;
        end = (len + 3) >> 2;
        fmt = 0;
    } else {
        start >>= 1;
        end = (len + 1) >> 1;
        fmt = 1;
    }
    SND_WaitForFreeCommand(1);
    SND_SetupChannelPcm(voice->ch, fmt, voice->p, repeatMode, start, end - start, 0, 0, 0x10, 0);
    SoundVoice_UpdateVolumePan(handle);
    if (handle == 0xFFFFFFFF) {
        return;
    }
    if (voice->p == 0) {
        return;
    }
    if (voice->state != 0) {
        return;
    }
    if (voice->b0 == 1) {
        SND_WaitForFreeCommand(1);
        frequency                       = voice->timer;
        *(volatile u16 *) REG_DIVCNT    = 0;
        *(volatile u32 *) REG_DIV_NUMER = 0xFFB0FF;
        *(volatile u64 *) REG_DIV_DENOM = (u32) frequency;
        while (*(volatile u16 *) REG_DIVCNT & 0x8000) {
        }
        SND_SetChannelTimer(1 << voice->ch, *(volatile s32 *) REG_DIV_RESULT);
    } else {
        SetDiv64_32((s64) voice->timer << 16, gSoundMixer.x12);
        data_02142410[voice->ch].x0 = GetDiv32();
    }
}
