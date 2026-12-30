/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 BitStream_ReadBits8(void *a, s32 b);
s32 BitStream_ReadBit(void *a);

/* Reads from the stream bit stream the number of beats before the next command: 1, 2 or 4 on 2 bits, otherwise a
 * variable-length value. */
s32 MusicSong_ReadDelay(void *stream) {
    s32 r = BitStream_ReadBits8(stream, 2);
    s32 total;

    switch (r) {
        case 0:
            return 1;
        case 1:
            return 2;
        case 2:
            return 4;
        case 3:
            break;
    }
    r = BitStream_ReadBits8(stream, 5);
    if (r == 0) {
        return 0;
    }
    if (r == 1) {
        return 3;
    }
    total = 0;
    if (r == 0x1f) {
        do {
            total += r;
            r = BitStream_ReadBits8(stream, 5);
        } while (r == 0x1f);
    }
    total += r;
    if (r == 0x1e) {
        total += BitStream_ReadBit(stream);
    }
    return total + 3;
}
