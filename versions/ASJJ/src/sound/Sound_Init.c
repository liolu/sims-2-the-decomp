/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gSound;
extern u8 gSoundMixer;
extern s32 gMusicCallbacks;

void Mem_Set(void *, s32, s32);
void SoundMixer_Init(void);
void BinkSetSoundSystem(s32, s32);
void SoundMixer_SetVoiceCount(s32);
void SoundMixer_Mix(void);
void Music_SetCallback(s32);
void SoundMixer_Start(void);

/* Initialises all the game sound: mixer, 0x20 software voices, music callback and Bink audio, then starts the
 * output. Called by main. */
void Sound_Init(void) {
    u8 voiceCount;

    Mem_Set(&gSound, 0, 0xC);
    ((volatile u8 *) &gSound)[9] = 0x20;
    SoundMixer_Init();
    BinkSetSoundSystem(0x20DAA8C, 0x40030);
    voiceCount                     = ((volatile u8 *) &gSound)[9];
    ((volatile u8 *) &gSound)[0xB] = ((volatile u8 *) &gSound)[0xB] | 0x80;
    SoundMixer_SetVoiceCount(voiceCount);
    if (((volatile u8 *) &gSound)[0xB] & 0x80) {
        if (((volatile u8 *) &gSound)[0xB] & 0x40) {
            if (!(*(volatile s32 *) (&gSoundMixer + 0xC) & 0xC)) {
                SoundMixer_Mix();
            }
        }
        ((volatile u8 *) &gSound)[0xB] = ((volatile u8 *) &gSound)[0xB] & ~0xC0;
    }
    {
        u8 t;
        u8 *p                          = &gSound;
        ((volatile u8 *) &gSound)[0xB] = 0;
        t                              = ((volatile u8 *) &gSound)[0xB];
        p[9]                           = voiceCount;
        p[0xA]                         = 0xFF;
        p[0xB]                         = t | 0x80;
        Music_SetCallback(gMusicCallbacks);
    }
    if (((volatile u8 *) &gSound)[0xB] & 0x80) {
        if (((volatile u8 *) &gSound)[0xB] & 0x40) {
            if (!(*(volatile s32 *) (&gSoundMixer + 0xC) & 0xC)) {
                SoundMixer_Mix();
            }
        }
        ((volatile u8 *) &gSound)[0xB] = ((volatile u8 *) &gSound)[0xB] & ~0xC0;
    }
    ((volatile u8 *) &gSound)[0] = 1;
    if (((volatile u8 *) &gSound)[0] != 1) {
        return;
    }
    ((volatile u8 *) &gSound)[0xB] = ((volatile u8 *) &gSound)[0xB] | 0x80;
    SoundMixer_Start();
    ((volatile u8 *) &gSound)[0xB] = ((volatile u8 *) &gSound)[0xB] & ~0xC0;
}
