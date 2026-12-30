/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void BitStream_WriteBits8(void *, s32, s32);
void BitStream_WriteBit(void *, s32);

/* Writes into the stream bit stream the wait of beats beats: 2 bits for 1, 2 or 4, otherwise a variable-length
 * value. */
void MusicSong_WriteDelay(s32 beats, void *stream) {
    s32 shortCode;
    u32 rest;
    void *p;

    p = stream;
    switch (beats) {
        case 1:
            shortCode = 0;
            break;
        case 2:
            shortCode = 1;
            break;
        case 4:
            shortCode = 2;
            break;
        default:
            shortCode = 3;
            break;
    }
    BitStream_WriteBits8(p, (u8) shortCode, 2);
    if (shortCode != 3) {
        return;
    }
    switch (beats) {
        case 0:
            BitStream_WriteBits8(p, 0, 5);
            return;
        case 3:
            BitStream_WriteBits8(p, 1, 5);
            return;
        default:
            break;
    }
    rest = beats - 3;
    while (rest >= 0x1F) {
        BitStream_WriteBits8(p, 0x1F, 5);
        rest -= 0x1F;
    }
    if (rest >= 0x1E) {
        BitStream_WriteBits8(p, 0x1E, 5);
        BitStream_WriteBit(p, (u8) (rest - 0x1E));
    } else {
        BitStream_WriteBits8(p, (u8) rest, 5);
    }
}
