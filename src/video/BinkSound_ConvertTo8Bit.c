/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

/* Converts signed 16-bit samples (src) to unsigned 8-bit (dst) over byteCount input bytes. */
void BinkSound_ConvertTo8Bit(s8 *dst, s16 *src, u32 byteCount) {
    s16 *in;
    s16 sample;
    s8 *out;
    u32 sampleCount;
    out         = dst;
    in          = src;
    sampleCount = byteCount >> 1;
    if (sampleCount == 0) {
        return;
    }
    do {
        sample = *in;
        in += 1;
        sampleCount -= 1;
        *out = (sample >> 8) + 0x80;
        out += 1;
    } while (sampleCount != 0);
}
