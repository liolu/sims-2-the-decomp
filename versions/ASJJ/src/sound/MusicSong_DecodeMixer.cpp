/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct BitStream BitStream;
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

extern "C" {
extern Tok data_02134a4c;
extern u8 data_021254fc[];
extern u8 data_02125508[][4];
extern u8 data_02125510[];
s32 BitStream_ReadBits32(BitStream *bs, s32 n);
u8 BitStream_ReadBits8(BitStream *bs, s32 n);
u32 BitStream_ReadBit(BitStream *bs);
u32 MusicSong_ReadDelay(BitStream *bs);
void MusicSong_DecodeTrackCommand(Tok **p, BitStream *bs, State *st);
void MusicSong_DecodeCommandArg(Tok **p, BitStream *bs, State *st, s32 kind);
void MusicSong_DecodeMixer(BitStream *bs, Tok *p, s32 *count, u8 *id, Hdr *hdr);
}

static inline void Fill(Tok **p, u32 n) {
    Tok z = data_02134a4c;
    u32 i;
    for (i = 0; i < n; i++) {
        *(*p)++ = z;
    }
}

/* Decompresses the mixer part of a song: song, tracks, tempo (50 + 5 x value), filter, instrument, octave and
 * starting variation, then the list of commands. */
void MusicSong_DecodeMixer(BitStream *bitStream, Tok *cmds, s32 *count, u8 *id, Hdr *hdr) {
    State decodeState;
    Tok *writePtr = cmds;
    Tok *cmdsEnd;
    u32 value;

    decodeState.kind  = 4;
    *count            = BitStream_ReadBits32(bitStream, 16);
    cmdsEnd           = writePtr + *count;
    *id               = BitStream_ReadBits8(bitStream, 4);
    hdr->f2           = BitStream_ReadBits8(bitStream, 8);
    hdr->fC           = BitStream_ReadBits8(bitStream, 5) * 5 + 50;
    hdr->fA           = BitStream_ReadBits8(bitStream, 5);
    hdr->fB           = BitStream_ReadBits8(bitStream, 5);
    hdr->f7           = BitStream_ReadBits8(bitStream, 3);
    hdr->f6           = BitStream_ReadBits8(bitStream, 2) - 1;
    hdr->fD           = BitStream_ReadBits8(bitStream, 1);
    decodeState.f16   = hdr->fA;
    decodeState.f17   = 0;
    decodeState.f18   = hdr->fB;
    decodeState.f19   = 0;
    decodeState.count = 0;
    value             = BitStream_ReadBits8(bitStream, 5);
    while (value == 31) {
        decodeState.count += 31;
        value = BitStream_ReadBits8(bitStream, 5);
    }
    decodeState.count += value;
    Fill(&writePtr, decodeState.count);
    if (writePtr == cmdsEnd) {
        return;
    }
    do {
        decodeState.shift = 0;
        switch (decodeState.kind) {
            case 0:
                MusicSong_DecodeTrackCommand(&writePtr, bitStream, &decodeState);
                break;
            case 1:
                break;
            case 2:
            case 3:
                value = BitStream_ReadBits8(bitStream, 5);
                if (value >= 27) {
                    MusicSong_DecodeCommandArg(&writePtr, bitStream, &decodeState,
                                               data_02125508[decodeState.kind - 2][value - 28]);
                } else {
                    writePtr->type = decodeState.kind + 5;
                    writePtr->arg  = value;
                    writePtr++;
                }
                break;
            case 4:
                value = BitStream_ReadBits8(bitStream, 3);
                switch (value) {
                    case 1:
                        value          = BitStream_ReadBit(bitStream);
                        writePtr->type = 6;
                        writePtr->arg  = value;
                        writePtr++;
                        break;
                    case 2:
                        value          = BitStream_ReadBits8(bitStream, 2);
                        writePtr->type = 4;
                        writePtr->arg  = value;
                        writePtr++;
                        break;
                    case 3:
                        value          = BitStream_ReadBit(bitStream);
                        writePtr->type = 5;
                        writePtr->arg  = value;
                        writePtr++;
                        break;
                    default:
                        MusicSong_DecodeCommandArg(&writePtr, bitStream, &decodeState, data_021254fc[value - 4]);
                        break;
                }
                break;
        }
        if (decodeState.shift == 0) {
            decodeState.kind = data_02125510[writePtr[-1].type];
        }
        decodeState.count = MusicSong_ReadDelay(bitStream);
        Fill(&writePtr, decodeState.count);
        if (writePtr > cmdsEnd) {
            return;
        }
    } while (writePtr != cmdsEnd);
}
