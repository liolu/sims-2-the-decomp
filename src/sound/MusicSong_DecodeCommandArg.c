/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK BitStream_ReadBits8(s32, s32);
M2C_UNK BitStream_ReadBit(s32);

/* Reads and appends a command of kind kind: 0 track (3 bits), 2 and 3 filter settings (5 bits), 4 tempo,
 * instrument or variation. */
void MusicSong_DecodeCommandArg(u8 **cursor, s32 bitStream, s32 state, s32 kind) {
    s32 value;

    switch (kind) {
        case 0:
            value        = BitStream_ReadBits8(bitStream, 3);
            (*cursor)[0] = 0;
            (*cursor)[1] = value;
            *cursor += 2;
            break;
        case 1:
            break;
        case 2:
        case 3:
            value        = BitStream_ReadBits8(bitStream, 5);
            (*cursor)[0] = kind + 5;
            (*cursor)[1] = value;
            *cursor += 2;
            break;
        case 4:
            value = BitStream_ReadBits8(bitStream, 2);
            switch (value) {
                case 1:
                    value        = BitStream_ReadBit(bitStream);
                    (*cursor)[0] = 6;
                    (*cursor)[1] = value;
                    *cursor += 2;
                    break;
                case 2:
                    value        = BitStream_ReadBits8(bitStream, 2);
                    (*cursor)[0] = 4;
                    (*cursor)[1] = value;
                    *cursor += 2;
                    break;
                case 3:
                    value        = BitStream_ReadBit(bitStream);
                    (*cursor)[0] = 5;
                    (*cursor)[1] = value;
                    *cursor += 2;
                    break;
            }
            break;
    }
}
