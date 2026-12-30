/* compiler: 1.2/sp2p3 */
#include "m2c.h"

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
    s32 h1c;
    u8 pad20[0x38 - 0x20];
    s32 pos[3];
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
    u8 pad2[0xac - 0x14];
    Ent ent[16];
} Cfg;

typedef struct {
    s32 x0;
    u8 pad[0x14];
} Chn;

typedef struct {
    u8 type;
    s32 a;
    s32 b;
} Param;

extern Ent gSoundVoiceSlots[];
extern Chan gSoftwareVoices[];
extern Cfg gSoundMixer;
extern Chn data_02142410[];

s32 SoundVoice_LoadSample(s32 idx, Ent *v, s32 flag, Param p);
void SoundVoice_SetupHwChannel(u32 h);
void SND_StartTimer(s32, s32, s32, s32);
s32 SND_GetCurrentCommandTag(void);
void SoundVoice_UpdateVolumePan(u32 h);
void SND_WaitForFreeCommand(s32);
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

static inline void Tail(u32 h) {
    Ent *e;
    s32 t;

    e = &gSoundVoiceSlots[h & 0xFF];
    if (h == 0xFFFFFFFF) {
        return;
    }
    if (e->p == 0) {
        return;
    }
    if (e->state != 0) {
        return;
    }
    if (e->b0 == 1) {
        SND_WaitForFreeCommand(1);
        t                            = e->timer;
        *(volatile u16 *) 0x04000280 = 0;
        *(volatile u32 *) 0x04000290 = 0xFFB0FF;
        *(volatile u64 *) 0x04000298 = (u32) t;
        while (*(volatile u16 *) 0x04000280 & 0x8000) {
        }
        SND_SetChannelTimer(1 << e->ch, *(volatile s32 *) 0x040002A0);
    } else {
        SetDiv64_32((s64) e->timer << 16, gSoundMixer.x12);
        data_02142410[e->ch].x0 = GetDiv32();
    }
}

/* Starts sample sampleId in one of the 16 slots: allowHardware = hardware channel allowed, then filter settings
 * and a 3D position or 0. Returns the id or -1. */
u32 SoundVoice_Play(u16 sampleId, s32 allowHardware, Param filterParams, s32 *pos) {
    volatile s32 fr[3];
    Chan *swVoice;
    u8 slot;
    u32 handle;
    Ent *voice;
    s32 i;
    s32 coord;

    handle = 0xFFFFFFFF;
    slot   = 0xff;
    for (i = 15; i >= 0; i--) {
        if (gSoundMixer.ent[i].p == 0) {
            slot = i;
            break;
        }
    }
    if (slot != 0xff) {
        voice = &gSoundVoiceSlots[slot];
        if (SoundVoice_LoadSample(sampleId, voice, allowHardware, filterParams) == 0) {
            return 0xFFFFFFFF;
        }
        if (pos == NULL) {
            voice->b7 = 0;
        } else {
            coord         = pos[0];
            fr[0]         = coord;
            voice->pos[0] = coord;
            coord         = pos[1];
            fr[1]         = coord;
            voice->pos[1] = coord;
            coord         = pos[2];
            fr[2]         = coord;
            voice->pos[2] = coord;
            voice->b7     = 1;
        }
        handle = slot | (sampleId << 8);
        if (voice->b0 == 1) {
            SoundVoice_SetupHwChannel(handle);
            SND_StartTimer(1 << voice->ch, 0, 0, 0);
            voice->h1c = SND_GetCurrentCommandTag();
        } else {
            swVoice = &gSoftwareVoices[voice->ch];
            if (voice->flags & 2) {
                swVoice->data = ((u32) voice->p >> 1) | 0x80000000;
            } else {
                swVoice->data = voice->p;
            }
            swVoice->pos = 0;
            if (voice->flags & 0x10) {
                swVoice->f10 = swVoice->data + voice->loopLen;
                swVoice->f14 = voice->loopLen - voice->loopStart;
            } else {
                swVoice->f10 = swVoice->data + voice->len;
                swVoice->f14 = 0;
            }
            SoundVoice_UpdateVolumePan(handle);
            Tail(handle);
        }
    }
    return handle;
}
