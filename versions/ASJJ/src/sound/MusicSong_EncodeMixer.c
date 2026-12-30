/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Tok {
    u8 type;
    u8 arg;
} Tok;

typedef struct Hdr {
    u8 pad0[2];
    u8 f2;
    u8 pad3[3];
    s8 f6;
    u8 f7;
    u8 pad8[2];
    u8 fA;
    u8 fB;
    u8 fC;
    u8 fD;
} Hdr;

typedef struct State {
    u8 pad0[8];
    u32 kind;
    u32 count;
    u8 pad10[5];
    u8 shift;
    u8 f16;
    u8 f17;
    u8 f18;
    u8 f19;
} State;

extern u8 data_02125510[];
extern u8 data_0212551c[][11];

void BitStream_WriteBits32(void *bs, u32 val, s32 count);
void BitStream_WriteBits8(void *bs, u8 val, s32 count);
void BitStream_WriteBit(void *bs, u8 val);
void MusicSong_WriteDelay(u32 n, void *bs);
void MusicSong_EncodeCommandArg(Tok *p, void *bs, State *st);

/* Compresses the mixer part of a song into the stream bitStream: cmds = commands, cmdCount = count, songId = song,
 * startSettings = starting settings. */
void MusicSong_EncodeMixer(void *bitStream, Tok *cmds, s32 cmdCount, u32 songId, Hdr *startSettings) {
    State encodeState;
    Tok *cmdsEnd;
    u8 mode;
    Tok *next;
    u8 code;

    cmdsEnd = cmds + cmdCount;
    if (cmdCount == 0) {
        cmdCount = 1;
    }
    encodeState.kind = 4;
    encodeState.f16  = startSettings->fA;
    encodeState.f17  = 0;
    encodeState.f18  = startSettings->fB;
    encodeState.f19  = 0;
    BitStream_WriteBits32(bitStream, cmdCount, 0x10);
    BitStream_WriteBits32(bitStream, songId, 4);
    BitStream_WriteBits8(bitStream, startSettings->f2, 8);
    BitStream_WriteBits8(bitStream, (startSettings->fC - 50) / 5, 5);
    BitStream_WriteBits8(bitStream, startSettings->fA, 5);
    BitStream_WriteBits8(bitStream, startSettings->fB, 5);
    BitStream_WriteBits8(bitStream, startSettings->f7, 3);
    BitStream_WriteBits8(bitStream, startSettings->f6 + 1, 2);
    BitStream_WriteBits8(bitStream, startSettings->fD, 1);
    encodeState.count = 0;
    while (cmds->type == 10 && cmds < cmdsEnd) {
        cmds++;
        encodeState.count++;
    }
    while (encodeState.count >= 31) {
        BitStream_WriteBits8(bitStream, 31, 5);
        encodeState.count -= 31;
    }
    BitStream_WriteBits8(bitStream, encodeState.count, 5);
    if (cmds == cmdsEnd) {
        return;
    }
    do {
        encodeState.count = 0;
        next              = cmds + 1;
        while (next->type == 10 && next < cmdsEnd) {
            next++;
            encodeState.count++;
        }
        encodeState.shift = 0;
        switch (encodeState.kind) {
            case 0:
                if (cmds->type == 0) {
                    MusicSong_EncodeCommandArg(cmds, bitStream, &encodeState);
                    BitStream_WriteBit(bitStream, 0);
                } else {
                    code = data_0212551c[0][cmds->type];
                    if (code == 12 && data_02125510[next->type] == 4) {
                        code              = 13;
                        encodeState.shift = 1;
                    }
                    BitStream_WriteBits8(bitStream, code, 4);
                    MusicSong_EncodeCommandArg(cmds, bitStream, &encodeState);
                }
                break;
            case 1:
                break;
            case 2:
            case 3:
                if (data_02125510[cmds->type] == encodeState.kind) {
                    BitStream_WriteBits8(bitStream, cmds->arg, 5);
                } else {
                    BitStream_WriteBits8(bitStream, data_0212551c[encodeState.kind][cmds->type], 5);
                    MusicSong_EncodeCommandArg(cmds, bitStream, &encodeState);
                }
                break;
            case 4:
                mode = data_0212551c[4][cmds->type];
                BitStream_WriteBits8(bitStream, mode, 3);
                if (data_02125510[cmds->type] == 4) {
                    if (mode == 1) {
                        BitStream_WriteBit(bitStream, cmds->arg);
                    } else if (mode == 2) {
                        BitStream_WriteBits8(bitStream, cmds->arg, 2);
                    } else if (mode == 3) {
                        BitStream_WriteBit(bitStream, cmds->arg);
                    }
                } else {
                    MusicSong_EncodeCommandArg(cmds, bitStream, &encodeState);
                }
                break;
        }
        if (encodeState.shift == 0) {
            encodeState.kind = data_02125510[cmds->type];
        }
        MusicSong_WriteDelay(encodeState.count, bitStream);
        cmds = next;
    } while (next != cmdsEnd);
}
