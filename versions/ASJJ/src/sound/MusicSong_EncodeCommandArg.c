/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 data_02125510;
extern u8 data_02125548;
void BitStream_WriteBits8(void *, u8, s32);
void BitStream_WriteBit(void *, u8);

/* Writes to stream bitStream the parameter of command command, with the number of bits specific to its kind
 * (track, filter, tempo, instrument, variation). */
void MusicSong_EncodeCommandArg(u8 *command, void *bitStream) {
    u8 idx  = command[0];
    u8 kind = *(&data_02125510 + idx);
    u8 subCode;
    switch (kind) {
        case 0:
            BitStream_WriteBits8(bitStream, command[1], 3);
            break;
        case 2:
        case 3:
            BitStream_WriteBits8(bitStream, command[1], 5);
            break;
        case 4:
            subCode = *(&data_02125548 + idx);
            BitStream_WriteBits8(bitStream, subCode, 2);
            if (subCode == 1) {
                BitStream_WriteBits8(bitStream, command[1], 1);
            } else if (subCode == 2) {
                BitStream_WriteBits8(bitStream, command[1], 2);
            } else if (subCode == 3) {
                BitStream_WriteBit(bitStream, command[1]);
            }
            break;
    }
}
