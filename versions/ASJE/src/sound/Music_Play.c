/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK SoundMixer_Stop(void);
M2C_UNK SoundMixer_Mix(void);
M2C_UNK SoundMixer_Start(void);
M2C_UNK Music_PlaySlot(s32, u32, u32);
extern volatile u8 gSound;
extern u8 gSoundMixer;
extern u8 gMusicTable;

/* Starts background music musicId (0 to 0x29), a row of gMusicTable: u16 song, u8 flags. Does not restart it if
 * already playing; a too-large number gives 0. */
void Music_Play(u32 musicId) {
    u32 id;

    if (((volatile u8 *) &gSound)[0xB] & 0x20) {
        return;
    }
    id = musicId;
    if (id >= 0x2A) {
        id = 0;
    }
    if (id == ((volatile u8 *) &gSound)[0xA]) {
        if (!(((volatile u8 *) &gSound)[0xB] & 2)) {
            return;
        }
    }
    if (((volatile u8 *) &gSound)[0] == 1) {
        ((volatile u8 *) &gSound)[0xB] |= 0x80;
        SoundMixer_Stop();
        if (((volatile u8 *) &gSound)[0xB] & 0x80) {
            if (((volatile u8 *) &gSound)[0xB] & 0x40) {
                if (!(*(u32 *) (&gSoundMixer + 0xC) & 0xC)) {
                    SoundMixer_Mix();
                }
            }
            ((volatile u8 *) &gSound)[0xB] = (u8) (((volatile u8 *) &gSound)[0xB] & ~0xC0);
        }
    }
    Music_PlaySlot(0, *(u16 *) (&gMusicTable + id * 4), *(u8 *) (&gMusicTable + 2 + id * 4));
    if (((volatile u8 *) &gSound)[0] == 1) {
        ((volatile u8 *) &gSound)[0xB] |= 0x80;
        SoundMixer_Start();
        ((volatile u8 *) &gSound)[0xB] = (u8) (((volatile u8 *) &gSound)[0xB] & ~0xC0);
    }
    ((volatile u8 *) &gSound)[0xB] = (u8) (((volatile u8 *) &gSound)[0xB] & ~2);
    if (!(((volatile u8 *) &gSound)[0xB] & 1)) {
        ((volatile u8 *) &gSound)[0xA] = id;
    }
}
