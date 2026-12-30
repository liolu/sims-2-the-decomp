/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 a, b, c;
} S12;

extern volatile u8 gSound[];
extern u8 gSoundMixer[];

void SoundMixer_SetFilter(S12 s);
void SoundMixer_Mix(void);

/* Applies a filter to the whole software mix; the 12-byte structure passed by value gives type, quality, cutoff
 * frequency and sample rate. */
void Sound_SetOutputFilter(S12 filterParams, s32 d) {
    u32 f;

    gSound[0xB] |= 0x80;
    SoundMixer_SetFilter(filterParams);
    f = gSound[0xB] & 0x80;
    if (!f) {
        return;
    }
    if (gSound[0xB] & 0x40) {
        if ((*(u32 *) (gSoundMixer + 0xC) & 0xC) == 0) {
            SoundMixer_Mix();
        }
    }
    gSound[0xB] &= ~0xC0;
}
