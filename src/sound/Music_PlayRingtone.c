/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    u16 a;
    u8 b;
    u8 c;
} E4;
extern volatile u8 gSound[];
extern u8 gSoundMixer[];
extern E4 gMusicTable[];
void SoundMixer_Stop(void);
void SoundMixer_Mix(void);
void Music_FadeSlotVolume(s32, s32, s32, s32);
void Music_PlaySlot(s32, s32, s32);
void SoundMixer_Start(void);

/* Plays music music on player 2, lowering the background music to 0x40; the game passes 0x19 to 0x1C for the four
 * phone ringtones. */
void Music_PlayRingtone(u32 music) {
    u32 id = music;
    if (gSound[0xb] & 0x20) {
        return;
    }
    if (id >= 0x2a) {
        id = 0;
    }
    if (gSound[0] == 1) {
        gSound[0xb] |= 0x80;
        SoundMixer_Stop();
        if (gSound[0xb] & 0x80) {
            if (gSound[0xb] & 0x40) {
                if (!(*(u32 *) (gSoundMixer + 0xc) & 0xc)) {
                    SoundMixer_Mix();
                }
            }
            gSound[0xb] &= ~0xc0;
        }
    }
    Music_FadeSlotVolume(0, 0xff, 0x40, 4);
    Music_PlaySlot(2, gMusicTable[id].a, gMusicTable[id].b);
    if (gSound[0] != 1) {
        return;
    }
    gSound[0xb] |= 0x80;
    SoundMixer_Start();
    gSound[0xb] &= ~0xc0;
}
