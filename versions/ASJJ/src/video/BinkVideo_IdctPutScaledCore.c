/* compiler: 1.2/sp3 */
#include "m2c.h"

/* Computes the inverse DCT of a dequantized 8x8 block and writes it as 16x16 by doubling each pixel; quantTable =
 * quantization table. */
void BinkVideo_IdctPutScaledCore(u8 *out, s32 stride, s16 *in, s32 *quantTable) {
    s32 tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7;
    s32 tmp10, tmp11, tmp12, tmp13;
    s32 z5, z10, z11, z12, z13;
    s32 c1, c2, c3, c4, c5, c6, c7;
    s32 *workPtr;
    u8 *nextRow;
    s32 ctr;
    s32 step;
    s32 sum, diff;
    u32 a, b, c, d;
    s32 work[64];

    nextRow = out + stride;
    step    = stride * 2;
    workPtr = work;
    for (ctr = 8; ctr > 0; ctr--) {
        c2 = in[16];
        c1 = in[8];
        c3 = in[24];
        c4 = in[32];
        c5 = in[40];
        c6 = in[48];
        c7 = in[56];
        if ((c1 | c2 | c3 | c4 | c5 | c6 | c7) == 0) {
            s32 dc      = (in[0] * quantTable[0]) >> 11;
            workPtr[0]  = dc;
            workPtr[8]  = dc;
            workPtr[16] = dc;
            workPtr[24] = dc;
            workPtr[32] = dc;
            workPtr[40] = dc;
            workPtr[48] = dc;
            workPtr[56] = dc;
            in++;
            quantTable++;
            workPtr++;
            continue;
        }

        tmp0 = (in[0] * quantTable[0]) >> 11;
        tmp1 = (c2 * quantTable[16]) >> 11;
        tmp2 = (c4 * quantTable[32]) >> 11;
        tmp3 = (c6 * quantTable[48]) >> 11;

        tmp10 = tmp0 + tmp2;
        tmp11 = tmp0 - tmp2;

        tmp13 = tmp1 + tmp3;
        tmp12 = (((tmp1 - tmp3) * 0xb50) >> 11) - tmp13;

        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;

        tmp4 = (c1 * quantTable[8]) >> 11;
        tmp5 = (c3 * quantTable[24]) >> 11;
        tmp6 = (c5 * quantTable[40]) >> 11;
        tmp7 = (c7 * quantTable[56]) >> 11;

        z13 = tmp6 + tmp5;
        z10 = tmp6 - tmp5;
        z11 = tmp4 + tmp7;
        z12 = tmp4 - tmp7;

        tmp7  = z11 + z13;
        tmp11 = ((z11 - z13) * 0xb50) >> 11;

        z5    = ((z10 + z12) * 0xec8) >> 11;
        tmp10 = ((z12 * 0x8a9) >> 11) - z5;
        tmp12 = ((z10 * -0x14e8) >> 11) + z5;

        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;

        workPtr[0]  = tmp0 + tmp7;
        workPtr[56] = tmp0 - tmp7;
        workPtr[8]  = tmp1 + tmp6;
        workPtr[48] = tmp1 - tmp6;
        workPtr[16] = tmp2 + tmp5;
        workPtr[40] = tmp2 - tmp5;
        workPtr[32] = tmp3 + tmp4;
        workPtr[24] = tmp3 - tmp4;

        in++;
        quantTable++;
        workPtr++;
    }

    workPtr = work;
    for (ctr = 0; ctr < 8; ctr++) {
        tmp10 = workPtr[0] + workPtr[4];
        tmp11 = workPtr[0] - workPtr[4];

        tmp13 = workPtr[2] + workPtr[6];
        tmp12 = (((workPtr[2] - workPtr[6]) * 0xb50) >> 11) - tmp13;

        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;

        z13 = workPtr[5] + workPtr[3];
        z10 = workPtr[5] - workPtr[3];
        z11 = workPtr[1] + workPtr[7];
        z12 = workPtr[1] - workPtr[7];

        tmp7  = z11 + z13;
        tmp11 = ((z11 - z13) * 0xb50) >> 11;

        z5    = ((z10 + z12) * 0xec8) >> 11;
        tmp10 = ((z12 * 0x8a9) >> 11) - z5;
        tmp12 = ((z10 * -0x14e8) >> 11) + z5;

        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;

        sum  = tmp0 + tmp7;
        diff = tmp0 - tmp7;
        a    = (((sum + 0x7f) >> 8) & 0xff);
        d    = (((diff + 0x7f) >> 8) & 0xff) << 16;
        sum  = tmp1 + tmp6;
        diff = tmp1 - tmp6;
        a |= (((sum + 0x7f) >> 8) & 0xff) << 16;
        d |= (((diff + 0x7f) >> 8) & 0xff);
        sum  = tmp2 + tmp5;
        diff = tmp2 - tmp5;
        b    = (((sum + 0x7f) >> 8) & 0xff);
        c    = (((diff + 0x7f) >> 8) & 0xff) << 16;
        sum  = tmp3 + tmp4;
        diff = tmp3 - tmp4;
        c |= (((sum + 0x7f) >> 8) & 0xff);
        b |= (((diff + 0x7f) >> 8) & 0xff) << 16;
        a |= a << 8;
        d |= d << 8;
        c |= c << 8;
        b |= b << 8;
        ((u32 *) out)[0]     = a;
        ((u32 *) out)[1]     = b;
        ((u32 *) out)[2]     = c;
        ((u32 *) out)[3]     = d;
        ((u32 *) nextRow)[0] = a;
        ((u32 *) nextRow)[1] = b;
        ((u32 *) nextRow)[2] = c;
        ((u32 *) nextRow)[3] = d;

        workPtr += 8;
        out += step;
        nextRow += step;
    }
}
