/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern void Mem_Set(void *p, s32 v, s32 n);
extern s32 Random_GetUpToFast(u16 v);
extern void SoundVoice_SetPitch(s32 a, s32 b);

extern void SoundMixer_Mix(void);
extern u8 gSoundTable;
extern u8 gSoundSamples;
extern u8 gSound;
extern u8 gSoundMixer;

typedef struct {
    u32 w[3];
} T12;
extern s32 SoundVoice_Play(u16 a, s32 b, T12 c, s32 e);

/* Plays sound effect soundIndex at position position (x, y, z, or 0) with a random variant from gSoundTable and
 * gSoundSamples. Returns the id, -1 on failure. */
s32 Sound_PlayAt(s32 soundIndex, s32 position) {
    T12 b;
    T12 a;
    u8 *sampleRow;
    s32 voiceId;
    s32 idx;
    s32 firstRow;
    s32 frequency;

    Mem_Set(&a, 0, 12);
    *(u8 *) &a                       = 7;
    b                                = a;
    idx                              = soundIndex * 4;
    firstRow                         = *(u16 *) (&gSoundTable + 2 + idx);
    voiceId                          = firstRow + Random_GetUpToFast((u16) (*(u16 *) (&gSoundTable + idx) - 1));
    sampleRow                        = &gSoundSamples + voiceId * 4;
    *(volatile u8 *) (&gSound + 0xb) = *(volatile u8 *) (&gSound + 0xb) | 0x80;
    if (*(u8 *) &b >= 3 && *(u8 *) &b < 7 && b.w[2] == 0) {
        b.w[2] = *(u16 *) (sampleRow + 2);
    }
    voiceId   = SoundVoice_Play(*(u16 *) sampleRow, 1, b, position);
    frequency = *(u16 *) (sampleRow + 2);
    if (frequency != 0) {
        *(volatile u8 *) (&gSound + 0xb) = *(volatile u8 *) (&gSound + 0xb) | 0x80;
        SoundVoice_SetPitch(voiceId, frequency);
        if (*(volatile u8 *) (&gSound + 0xb) & 0x80) {
            if (*(volatile u8 *) (&gSound + 0xb) & 0x40) {
                if ((*(s32 *) (&gSoundMixer + 0xc) & 0xc) == 0) {
                    SoundMixer_Mix();
                }
            }
            *(volatile u8 *) (&gSound + 0xb) = *(volatile u8 *) (&gSound + 0xb) & ~0xc0;
        }
    }
    if (*(volatile u8 *) (&gSound + 0xb) & 0x80) {
        if (*(volatile u8 *) (&gSound + 0xb) & 0x40) {
            if ((*(s32 *) (&gSoundMixer + 0xc) & 0xc) == 0) {
                SoundMixer_Mix();
            }
        }
        *(volatile u8 *) (&gSound + 0xb) = *(volatile u8 *) (&gSound + 0xb) & ~0xc0;
    }
    return voiceId;
}
