/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk021424f8 {
    u8 unk0[0xB];
    volatile u8 flags;
} Unk021424f8;

typedef struct Unk02142e48 {
    u8 unk0[0x54];
    u16 unk54;
} Unk02142e48;

typedef struct Unk02142848 {
    u8 unk0[0xC];
    u32 unkC;
} Unk02142848;

extern Unk021424f8 gSound;
extern Unk02142e48 gSoundDeclick;
extern Unk02142848 gSoundMixer;
void SoundMixer_Mix(void);

/* Gives hardware channels 4 and 5 (mask 0x30 of the free channels) back to the game after a Bink video closes. */
void Sound_ReleaseVideoChannels(void) {
    gSound.flags |= 0x80;
    gSoundDeclick.unk54 |= 0x30;
    if (!(gSound.flags & 0x80)) {
        return;
    }
    if ((gSound.flags & 0x40) && !(gSoundMixer.unkC & 0xC)) {
        SoundMixer_Mix();
    }
    gSound.flags &= ~0xC0;
}
