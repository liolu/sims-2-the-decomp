/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Entry021428f4 {
    u8 unk0[0x38];
    s32 unk38;
    s32 unk3C;
    s32 unk40;
} Entry021428f4;

extern Entry021428f4 gSoundVoiceSlots[];
extern Entry021428f4 data_02142d34[];
extern u8 gSoundMixer[];

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: clears the 3D position of every sound voice slot and the listener vectors of the sound
 * mixer. */
__declspec(INIT) void __sinit_02117584(void) {
    Entry021428f4 *voice = gSoundVoiceSlots;
    do {
        voice->unk38 = 0;
        voice->unk3C = 0;
        voice->unk40 = 0;
        voice++;
    } while (voice != data_02142d34);
    *(s32 *) (gSoundMixer + 0x61C) = 0;
    *(s32 *) (gSoundMixer + 0x620) = 0;
    *(s32 *) (gSoundMixer + 0x624) = 0;
    *(s32 *) (gSoundMixer + 0x628) = 0;
    *(s32 *) (gSoundMixer + 0x62C) = 0;
    *(s32 *) (gSoundMixer + 0x630) = 0;
}
