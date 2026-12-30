/* compiler: 1.2/sp3 */
#include "m2c.h"

/* Computes the inverse DCT of a dequantized 8x8 block and writes it into the picture; stride = line stride,
 * quantTable = quantization table. */
void BinkVideo_IdctPutCore(u8 *out, s32 stride, s16 *in, s32 *quantTable) {
    s32 tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7;
    s32 tmp10, tmp11, tmp12, tmp13;
    s32 z5, z10, z11, z12, z13;
    s32 c1, c2, c3, c4, c5, c6, c7;
    s32 *workPtr;
    s32 ctr;
    s32 work[64];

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

        out[0] = (tmp0 + tmp7 + 0x7f) >> 8;
        out[7] = (tmp0 - tmp7 + 0x7f) >> 8;
        out[1] = (tmp1 + tmp6 + 0x7f) >> 8;
        out[6] = (tmp1 - tmp6 + 0x7f) >> 8;
        out[2] = (tmp2 + tmp5 + 0x7f) >> 8;
        out[5] = (tmp2 - tmp5 + 0x7f) >> 8;
        out[4] = (tmp3 + tmp4 + 0x7f) >> 8;
        out[3] = (tmp3 - tmp4 + 0x7f) >> 8;

        workPtr += 8;
        out += stride;
    }
}
