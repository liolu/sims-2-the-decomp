/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_021254f8[];

u32 BitStream_ReadBits8(u32, s32);
void MusicSong_DecodeCommandArg(u8 **, u32, u8 *, s32);

/* Decodes a command that follows a track toggle: code 0 to 7 = one track, 14 = mask of 8 tracks, else switches to
 * another kind of command. */
void MusicSong_DecodeTrackCommand(u8 **cursor, u32 bitStream, u8 *state) {
    u32 v;
    u32 trackMask;
    s32 i;
    s32 kind;

    v = BitStream_ReadBits8(bitStream, 4);
    if (v < 8) {
        (*cursor)[0] = 0;
        (*cursor)[1] = v;
        *cursor += 2;
        return;
    }
    if (v == 0xE) {
        trackMask = BitStream_ReadBits8(bitStream, 8);
        for (i = 0; i < 8; i++) {
            if (trackMask & (1 << i)) {
                (*cursor)[0] = 0;
                (*cursor)[1] = i;
                *cursor += 2;
            }
        }
        return;
    }
    kind = data_021254f8[v];
    if (v == 0xD) {
        state[0x15] = 1;
    }
    MusicSong_DecodeCommandArg(cursor, bitStream, state, kind);
}
