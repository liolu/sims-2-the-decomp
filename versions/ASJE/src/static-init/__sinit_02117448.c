/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Entry021428f4 {
    u8 unk0[0x38];
    s32 unk38;
    s32 unk3C;
    s32 unk40;
} Entry021428f4;

extern Entry021428f4 gSoundVoiceSlots[];
extern Entry021428f4 data_02142bf4[];
extern u8 gSoundMixer[];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02117448(void) {
    Entry021428f4 *p = gSoundVoiceSlots;
    do {
        p->unk38 = 0;
        p->unk3C = 0;
        p->unk40 = 0;
        p++;
    } while (p != data_02142bf4);
    *(s32 *) (gSoundMixer + 0x61C) = 0;
    *(s32 *) (gSoundMixer + 0x620) = 0;
    *(s32 *) (gSoundMixer + 0x624) = 0;
    *(s32 *) (gSoundMixer + 0x628) = 0;
    *(s32 *) (gSoundMixer + 0x62C) = 0;
    *(s32 *) (gSoundMixer + 0x630) = 0;
}
