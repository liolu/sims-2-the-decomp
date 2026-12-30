/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct BitStream BitStream;
typedef struct Tok {
    u8 a;
    u8 b;
} Tok;

extern "C" {
extern Tok data_02134a4c;
s32 BitStream_ReadBits32(BitStream *bs, s32 n);
u8 BitStream_ReadBits8(BitStream *bs, s32 n);
s32 BitStream_ReadBit(BitStream *bs);
u32 MusicSong_ReadDelay(BitStream *bs);
void MusicSong_DecodeKeyboard(BitStream *bs, Tok *p, s32 *count);
}

static inline Tok *Fill(Tok *p, u32 n) {
    Tok z = data_02134a4c;
    u32 i;
    for (i = 0; i < n; i++) {
        *p++ = z;
    }
    return p;
}

/* Decompresses the keyboard part of a song from the bit stream bitStream into commands cmds; 4-bit codes: 0 to 13
 * note, 14 octave, 15 held mode. */
void MusicSong_DecodeKeyboard(BitStream *bitStream, Tok *cmds, s32 *count) {
    Tok *cmdsEnd;
    u32 restCount;
    s32 value;

    *count    = BitStream_ReadBits32(bitStream, 16);
    cmdsEnd   = cmds + *count;
    restCount = 0;
    value     = BitStream_ReadBits8(bitStream, 5);
    while (value == 31) {
        restCount += 31;
        value = BitStream_ReadBits8(bitStream, 5);
    }
    restCount += value;
    cmds = Fill(cmds, restCount);
    if (cmds == cmdsEnd) {
        return;
    }
    do {
        value = BitStream_ReadBits8(bitStream, 4);
        if (value == 14) {
            if (BitStream_ReadBit(bitStream) == 0) {
                cmds->a = 2;
                cmds->b = 0;
                cmds++;
            } else {
                cmds->a = 3;
                cmds->b = 0;
                cmds++;
            }
        } else if (value == 15) {
            cmds->a = 9;
            cmds->b = 0;
            cmds++;
        } else {
            cmds->a = 1;
            cmds->b = value;
            cmds++;
        }
        cmds = Fill(cmds, MusicSong_ReadDelay(bitStream));
        if (cmds > cmdsEnd) {
            return;
        }
    } while (cmds != cmdsEnd);
}
