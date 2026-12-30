/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Music_PlaySlot(M2C_UNK, u16, M2C_UNK);
void SoundMixer_Mix(s32);
void SoundMixer_Start(void);
s32 SoundMixer_Stop(void);
extern M2C_UNK gMusicTable;
extern u8 gSound;
extern s32 gSoundMixer;

/* Plays music music once on player 1; the background music is paused and resumes at the end. A number of 0x2A or
 * above gives 0. */
s32 Music_PlayJingle(u32 music) {
    s32 tmp;

    tmp = ((volatile u8 *) &gSound)[0xB] & 0x20;
    if (tmp != 0) {
        return tmp;
    }
    if (music >= 0x2A) {
        music = 0;
    }
    if (((volatile u8 *) &gSound)[0] == 1) {
        ((volatile u8 *) &gSound)[0xB] = (u8) (((volatile u8 *) &gSound)[0xB] | 0x80);
        SoundMixer_Stop();
        tmp = ((volatile u8 *) &gSound)[0xB] & 0x80;
        if (tmp != 0) {
            if (((volatile u8 *) &gSound)[0xB] & 0x40) {
                tmp = *(volatile s32 *) ((u8 *) &gSoundMixer + 0xC) & 0xC;
                if (tmp == 0) {
                    SoundMixer_Mix(tmp);
                }
            }
            ((volatile u8 *) &gSound)[0xB] = (u8) (((volatile u8 *) &gSound)[0xB] & ~0xC0);
        }
    }
    Music_PlaySlot(1, *(u16 *) ((u8 *) &gMusicTable + music * 4), 0);
    if (((volatile u8 *) &gSound)[0] != 1) {
        return (s32) &gSound;
    }
    ((volatile u8 *) &gSound)[0xB] = (u8) (((volatile u8 *) &gSound)[0xB] | 0x80);
    SoundMixer_Start();
    ((volatile u8 *) &gSound)[0xB] = (u8) (((volatile u8 *) &gSound)[0xB] & ~0xC0);
    return (s32) &gSound;
}
