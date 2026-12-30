/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Second-order recursive filter on 16-bit samples: input, output, count, five coefficients in 2.14 and previous
 * state. */
void SoundFilter_BiquadS16(s16 *input, s16 *output, u32 sampleCount, s16 *coefs, s16 *state) {
    s16 inHistory[3]  = {0, 0, 0};
    s16 outHistory[2] = {0, 0};
    u32 i;
    s32 acc;
    s16 *feedback = coefs + 3;
    s16 sample;

    if (state != 0) {
        inHistory[0]  = state[2];
        inHistory[1]  = state[1];
        inHistory[2]  = state[0];
        outHistory[0] = state[4];
        outHistory[1] = state[3];
    }
    for (i = 0; i < sampleCount; i++) {
        sample       = input[i];
        inHistory[2] = inHistory[1];
        inHistory[1] = inHistory[0];
        inHistory[0] = sample;
        acc          = coefs[0] * inHistory[0];
        acc += coefs[1] * inHistory[1];
        acc += coefs[2] * inHistory[2];
        acc += feedback[0] * outHistory[0];
        acc += feedback[1] * outHistory[1];
        acc >>= 14;
        if (acc >= 0x8000) {
            acc = 0x7fff;
        } else if (acc < -0x8000) {
            acc = -0x8000;
        }
        output[i]     = acc;
        outHistory[1] = outHistory[0];
        outHistory[0] = acc;
    }
}
