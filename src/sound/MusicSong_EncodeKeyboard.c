/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 type;
    u8 arg;
} Cmd;

void BitStream_WriteBits32(void *obj, s32 n, s32 k);
void BitStream_WriteBits8(void *obj, s32 a, s32 b);
void BitStream_WriteBit(void *obj, s32 a);
void MusicSong_WriteDelay(s32 n, void *obj);

/* Compresses the n keyboard commands of cmds into the stream bitStream: 16-bit count, 4-bit codes and
 * variable-length durations. */
void MusicSong_EncodeKeyboard(void *bitStream, Cmd *cmds, s32 cmdCount) {
    Cmd *cmdsEnd;
    Cmd *next;
    u32 leadRests;
    s32 restCount;

    cmdsEnd = cmds + cmdCount;
    if (cmdCount == 0) {
        cmdCount = 1;
    }
    BitStream_WriteBits32(bitStream, cmdCount, 0x10);
    leadRests = 0;
    while (cmds->type == 10 && cmds < cmdsEnd) {
        cmds++;
        leadRests++;
    }
    while (leadRests >= 31) {
        BitStream_WriteBits8(bitStream, 31, 5);
        leadRests -= 31;
    }
    BitStream_WriteBits8(bitStream, (u8) leadRests, 5);
    if (cmds == cmdsEnd) {
        return;
    }
    do {
        restCount = 0;
        next      = cmds + 1;
        while (next->type == 10 && next < cmdsEnd) {
            next++;
            restCount++;
        }
        switch (cmds->type) {
            case 1:
                BitStream_WriteBits8(bitStream, cmds->arg, 4);
                break;
            case 2:
                BitStream_WriteBits8(bitStream, 14, 4);
                BitStream_WriteBit(bitStream, 0);
                break;
            case 3:
                BitStream_WriteBits8(bitStream, 14, 4);
                BitStream_WriteBit(bitStream, 1);
                break;
            case 9:
                BitStream_WriteBits8(bitStream, 15, 4);
                break;
        }
        MusicSong_WriteDelay(restCount, bitStream);
        cmds = next;
    } while (next != cmdsEnd);
}
