/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern volatile u8 gSound[];
extern volatile s32 gSoundMixer[];
extern void Music_StopSlot(s32);
extern void SoundMixer_Mix(s32);

/* Stops the three players, forgets the current music (0x2A at gSound+0xA) and clears the pause state; does nothing
 * if bit 0x20 is set. */
s32 Music_StopAll(void) {
    s32 locked;
    locked = gSound[0xB] & 0x20;
    if (locked != 0) {
        return locked;
    }
    gSound[0xB] = (u8) (gSound[0xB] | 0x80);
    Music_StopSlot(4);
    {
        u8 x        = gSound[0xB];
        gSound[0xA] = 0x2A;
        gSound[0xB] = (u8) (x & ~1);
    }
    if (!(gSound[0xB] & 0x80)) {
        return (s32) gSound;
    }
    if (gSound[0xB] & 0x40) {
        locked = gSoundMixer[3] & 0xC;
        if (locked == 0) {
            SoundMixer_Mix(locked);
        }
    }
    gSound[0xB] = (u8) (gSound[0xB] & ~0xC0);
    return (s32) gSound;
}
