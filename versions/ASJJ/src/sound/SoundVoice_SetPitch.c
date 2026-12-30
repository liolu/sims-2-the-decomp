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
    u32 data;
    s32 pos;
    s32 f8;
    u16 vol;
    u16 fe;
    u32 f10;
    u32 f14;
} Chan;

typedef struct {
    u8 pad[0x12];
    u16 x12;
} Cfg;

typedef struct {
    s32 x0;
    u8 pad[0x14];
} Chn;

extern Ent gSoundVoiceSlots[];
extern Chan gSoftwareVoices[];
extern Cfg gSoundMixer;
extern Chn data_02142070[];

void SND_WaitForFreeCommand(s32);
void SND_SetChannelTimer(s32, s32);

static inline s32 valid(u32 h) {
    Ent *e;
    if (h != 0xFFFFFFFF) {
        e = &gSoundVoiceSlots[h & 0xFF];
        if ((h & 0xFF) < 0x10 && e->p != 0 && e->id == (h >> 8) && e->state <= 1) {
            return 1;
        }
    }
    return 0;
}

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

/* Changes the playback frequency of valid effect handle (frequency in Hz); a sign change reverses the direction of
 * a software voice. */
void SoundVoice_SetPitch(u32 handle, s32 frequency) {
    Ent *voice;
    Chan *swVoice;
    u32 startOffset;
    u32 endOffset;

    if (!valid(handle)) {
        return;
    }
    voice = &gSoundVoiceSlots[handle & 0xFF];
    if (voice->b0 == 0 && (voice->timer & 0x80000000) != (frequency & 0x80000000)) {
        swVoice = &gSoftwareVoices[voice->ch];
        if (frequency < 0) {
            endOffset = 0;
            if (voice->flags & 0x10) {
                swVoice->f14 = voice->loopStart - voice->loopLen;
                startOffset  = voice->loopLen;
            } else {
                startOffset = voice->len;
            }
        } else {
            startOffset = 0;
            if (voice->flags & 0x10) {
                swVoice->f14 = voice->loopLen - voice->loopStart;
                endOffset    = voice->loopLen;
            } else {
                endOffset = voice->len;
            }
        }
        if (voice->flags & 2) {
            swVoice->data = (((u32) voice->p >> 1) | 0x80000000) + startOffset;
            swVoice->f10  = (((u32) voice->p >> 1) | 0x80000000) + endOffset;
        } else {
            swVoice->data = voice->p + startOffset;
            swVoice->f10  = voice->p + endOffset;
        }
    }
    voice->timer = frequency;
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
        data_02142070[voice->ch].x0 = GetDiv32();
    }
}
