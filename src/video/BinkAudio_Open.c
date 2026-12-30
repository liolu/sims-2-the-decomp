/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct Dec {
    u32 n;
    s32 scale;
    u32 size;
    u32 size16;
    u32 ch;
    s32 buf4;
    s32 unk_18;
    u32 nbands;
    u32 *bands;
    s32 *buf1;
    s32 buf2;
    s32 buf3;
    u32 flags;
} Dec;

extern u32 data_02138838[];

void Bink_PushMallocAdd(void *p, u32 size);
Dec *Bink_PushMallocCommit(u32 size);
void memset(void *p, s32 v, u32 n);
s32 _ffltu(u32 v);
s32 _fsqrt(s32 v);
s32 _ffix(s32 v);
s32 _fdiv(s32 a, s32 b);
s32 _fmul(s32 a, s32 b);

/* Creates a Bink audio decoder: rate = sample rate, channels = channels, flags = flags (1 for the DCT version);
 * picks blocks of 512, 1024 or 2048 and computes the bands. */
Dec *BinkAudio_Open(u32 rate, u32 channels, u32 flags) {
    u32 *b0;
    s32 *b1;
    s32 b2;
    s32 b3;
    s32 b4;
    u32 i;
    u32 blockLen;
    u32 totalLen;
    u32 half;
    u32 bufBytes;
    u32 nyquist;
    u32 useDct;
    u32 j;
    Dec *decoder;

    if (rate >= 44100) {
        blockLen = 0x800;
    } else if (rate >= 22050) {
        blockLen = 0x400;
    } else {
        blockLen = 0x200;
    }
    useDct   = flags & 1;
    totalLen = blockLen * channels;
    bufBytes = totalLen * 2;
    if (useDct == 0) {
        rate     = rate * channels;
        blockLen = totalLen;
        channels = 1;
    }
    half    = blockLen >> 1;
    nyquist = (rate + 1) >> 1;
    for (i = 0; i < 25; i++) {
        if (data_02138838[i] >= nyquist) {
            break;
        }
    }
    Bink_PushMallocAdd(&b0, (i + 1) * 4);
    Bink_PushMallocAdd(&b1, (_ffix(_fsqrt(_ffltu(half))) + 2) * 4);
    if (useDct != 0) {
        Bink_PushMallocAdd(&b2, blockLen * 20 / 4);
    } else {
        Bink_PushMallocAdd(&b2, half * 4 - 1);
    }
    Bink_PushMallocAdd(&b3, bufBytes / 2);
    Bink_PushMallocAdd(&b4, bufBytes);
    decoder = Bink_PushMallocCommit(0x34);
    if (decoder == 0) {
        return 0;
    }
    memset(decoder, 0, 0x34);
    decoder->bands  = b0;
    decoder->buf1   = b1;
    decoder->buf2   = b2;
    decoder->buf3   = b3;
    decoder->buf4   = b4;
    decoder->flags  = flags;
    decoder->ch     = channels;
    decoder->nbands = i;
    decoder->n      = blockLen;
    decoder->size   = bufBytes;
    decoder->size16 = bufBytes / 16;
    decoder->scale  = _ffix(_fmul(0x4B800000, _fdiv(0x40000000, _fsqrt(_ffltu(blockLen)))));
    for (j = 0; j < i; j++) {
        decoder->bands[j] = half * data_02138838[j] / nyquist;
        if (decoder->bands[j] == 0) {
            decoder->bands[j] = 1;
        }
    }
    decoder->bands[j] = half;
    decoder->buf1[0]  = 0;
    decoder->unk_18   = 1;
    return decoder;
}
