/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 p0;
    s32 p4;
    u16 gen;
    u8 id;
    u8 low : 1;
    u8 st : 6;
    u8 top : 1;
    u8 pad[0x10];
    s32 h1c;
    u8 pad2[0x44 - 0x20];
} Ent;

extern Ent gSoundVoiceSlots[];
extern u8 data_02142e7c;

void SoundMixer_CutVoice(s32 x);
void SND_WaitForFreeCommand(s32 x);
s32 SND_StopTimer(s32 a, s32 b, s32 c, s32 d);
s32 SND_GetCurrentCommandTag(void);
void Mem_Free(void);

/* Stops effect handle: on a hardware channel it is freed after the command completes, on a software voice it is
 * cut and freed at once. waitMode = wait mode. */
void SoundVoice_Stop(u32 handle, s32 waitMode) {
    Ent *voice;
    s32 isValid;
    volatile u32 pad[1];

    if (handle == 0xffffffff) {
        return;
    }
    voice = &gSoundVoiceSlots[handle & 0xff];
    if (handle != 0xffffffff && (handle & 0xff) < 0x10 && voice->p0 != 0 && voice->gen == (handle >> 8) && voice->st <= 1) {
        isValid = 1;
    } else {
        isValid = 0;
    }
    if (isValid) {
        if (voice->low == 1) {
            if (voice->st == 0) {
                SND_WaitForFreeCommand(1);
                SND_StopTimer(1 << voice->id, 0, 0, 0);
                voice->h1c = SND_GetCurrentCommandTag();
            }
            if (waitMode != 0) {
                if (waitMode == 1) {
                    voice->st = 3;
                }
            } else {
                voice->st = 2;
            }
        } else {
            SoundMixer_CutVoice(voice->id);
            (&data_02142e7c)[voice->id] = 3;
            if (voice->p0 != 0) {
                Mem_Free();
                voice->p0 = 0;
            }
        }
    } else {
        if (waitMode == 1) {
            if (voice->st == 0) {
                voice->st = 1;
            }
        }
    }
}
