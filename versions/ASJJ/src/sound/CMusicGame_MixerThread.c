/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Hardware divider and square root registers, saved around the update (CP_SaveContext / CPi_RestoreContext). */
struct Func020a8698MathState {
    u32 div[4];
    u32 sqrt[2];
    u16 divMode;
    u16 sqrtMode;
};

struct Func020a8698Flags {
    u8 unk_00[0xb];
    // volatile: SoundVoice_UpdateVolumePan sets bit 0x40 here while Sound_SetVolume holds bit 0x80
    volatile u8 unk_0B;
};

struct Func020a8698Config {
    u8 unk_00[0xc];
    u32 unk_0C;
};

struct Func020a8698Obj {
    u8 unk_00[0x8bc];
    s32 unk_8BC;
    u8 unk_8C0[0xa52 - 0x8c0];
    u8 unk_A52;
    u8 unk_A53[0xa6c - 0xa53];
    u8 unk_A6C;
    u8 unk_A6D;
};

extern struct Func020a8698Flags gSound;
extern struct Func020a8698Config gSoundMixer;

void CP_SaveContext(struct Func020a8698MathState *);
void SoundMixer_Mix(void);
void CPi_RestoreContext(struct Func020a8698MathState *);
void OS_Sleep(s32);

/* Separate thread of the music mixer: calls SoundMixer_Mix every +0x8BC milliseconds if the lock is free, until
 * +0xA6D is 1. */
void CMusicGame_MixerThread(struct Func020a8698Obj *self) {
    struct Func020a8698MathState math;

    do {
        if ((self->unk_A52 & 1) == 0 && (gSoundMixer.unk_0C & 4) == 0) {
            gSound.unk_0B;
            CP_SaveContext(&math);
            self->unk_A52 &= ~8;
            self->unk_A52 |= 0x20;
            while ((self->unk_A52 & 8) == 0) {
                SoundMixer_Mix();
            }
            self->unk_A52 &= ~0x20;
            CPi_RestoreContext(&math);
        } else {
            self->unk_A6C |= 1;
        }
        OS_Sleep(self->unk_8BC);
    } while (self->unk_A6D != 1);
    self->unk_A6D = 2;
}
