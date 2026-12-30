/* compiler: 1.2/sp2p3 */
#include "m2c.h"
void Mem_Set(void *, s32, s32);
typedef struct {
    u8 a;
    u8 p0[3];
    u8 b;
    u8 p1;
    u16 c;
    s32 d;
} Rec;

/* Fills the 12 bytes of filter settings: outParams = output, type = type, sampleRate = sample rate, cutoff =
 * cutoff frequency, quality = quality. */
void SoundFilter_MakeParams(Rec *outParams, s32 type, s32 sampleRate, s32 cutoff, s32 quality) {
    Rec r;

    Mem_Set(&r, 0, 12);
    r.a        = type;
    r.d        = sampleRate;
    r.c        = cutoff;
    r.b        = quality;
    *outParams = r;
}
