/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

typedef struct Ent {
    void *p;
    u8 pad4;
    u8 b5;
    u8 pad6[2];
    u16 id;
    u8 idx;
    u8 f0 : 1;
    u8 state : 6;
    u8 f7 : 1;
    u8 padC[0x1C - 0xC];
    s32 x1c;
    u8 pad20[0x44 - 0x20];
} Ent;

typedef struct G {
    u8 pad0[0xAC];
    Ent ents[16];
    u8 pad4ec[0x634 - 0x4EC];
    u8 arr[0x20];
    u16 mask;
} G;

extern G gSoundMixer;
extern u8 gSoftwareVoices[];

s32 SND_IsFinishedCommandTag(s32);
u16 SND_GetChannelStatus(void);
s32 Mem_Free(void *);
void SoundVoice_UpdateVolumePan(s32);
void SND_WaitForCommandProc(s32);

static inline void Release(Ent *e) {
    if (e->p != 0) {
        Mem_Free(e->p);
        e->p = 0;
    }
}

/* Walks the 16 slots: frees the memory and channel of finished effects and updates volume and panning of the 3D
 * effects still active. */
void SoundVoice_ReleaseFinished(void) {
    s32 i;
    u32 channelMask;
    Ent *voice;

    voice = &gSoundMixer.ents[15];
    for (i = 15; i >= 0; voice--, i--) {
        if (voice->p == 0) {
            continue;
        }
        if (voice->f0 == 1) {
            channelMask = 1 << voice->idx;
            switch (voice->state) {
                case 0:
                    if (!(voice->b5 & 0x10) && SND_IsFinishedCommandTag(voice->x1c) == 1 &&
                        (SND_GetChannelStatus() & channelMask) == 0) {
                        Release(voice);
                        gSoundMixer.mask |= channelMask;
                    } else if (voice->f7) {
                        SoundVoice_UpdateVolumePan(i | (gSoundMixer.ents[i].id << 8));
                    }
                    break;
                case 3:
                    SND_WaitForCommandProc(voice->x1c);
                    Release(voice);
                    gSoundMixer.mask |= channelMask;
                    break;
                case 2:
                    if (SND_IsFinishedCommandTag(voice->x1c) == 1) {
                        Release(voice);
                        gSoundMixer.mask |= channelMask;
                    }
                    break;
                case 1:
                    break;
            }
        } else {
            switch (voice->state) {
                case 0:
                    if (*(s32 *) (gSoftwareVoices + voice->idx * 0x18) == 0) {
                        Release(voice);
                        gSoundMixer.arr[voice->idx] = 3;
                    } else if (voice->f7) {
                        SoundVoice_UpdateVolumePan(i | (gSoundMixer.ents[i].id << 8));
                    }
                    break;
                case 1:
                case 2:
                case 3:
                    break;
            }
        }
    }
}
