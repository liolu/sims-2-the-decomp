/* compiler: 1.2/sp3 */
#include "m2c.h"

void fftsg_cftmdl1(s32 n, s32 *a, s32 *w);
void fftsg_cftmdl2(s32 n, s32 *a, s32 *w);
void fftsg_cftfx41(s32 n, s32 *a, s32 nw, s32 *w);
void fftsg_cftfx42(s32 n, s32 *a, s32 nw, s32 *w);

/* Walks without recursion all remaining stages of a first type FFT sub-block, down to 512 values. Probable name,
 * from an older version of the Ooura library. */
void fftsg_cftexp1(s32 size, s32 *data, s32 tableSize, s32 *twiddles) {
    s32 j;
    s32 k;
    s32 blockSize;

    blockSize = size >> 2;
    while (blockSize > 128) {
        for (k = blockSize; k < size; k <<= 2) {
            for (j = k - blockSize; j < size; j += 4 * k) {
                fftsg_cftmdl1(blockSize, &data[j], &twiddles[tableSize - (blockSize >> 1)]);
                fftsg_cftmdl2(blockSize, &data[k + j], &twiddles[tableSize - blockSize]);
                fftsg_cftmdl1(blockSize, &data[2 * k + j], &twiddles[tableSize - (blockSize >> 1)]);
            }
        }
        fftsg_cftmdl1(blockSize, &data[size - blockSize], &twiddles[tableSize - (blockSize >> 1)]);
        blockSize >>= 2;
    }
    for (k = blockSize; k < size; k <<= 2) {
        for (j = k - blockSize; j < size; j += 4 * k) {
            fftsg_cftmdl1(blockSize, &data[j], &twiddles[tableSize - (blockSize >> 1)]);
            fftsg_cftfx41(blockSize, &data[j], tableSize, twiddles);
            fftsg_cftmdl2(blockSize, &data[k + j], &twiddles[tableSize - blockSize]);
            fftsg_cftfx42(blockSize, &data[k + j], tableSize, twiddles);
            fftsg_cftmdl1(blockSize, &data[2 * k + j], &twiddles[tableSize - (blockSize >> 1)]);
            fftsg_cftfx41(blockSize, &data[2 * k + j], tableSize, twiddles);
        }
    }
    fftsg_cftmdl1(blockSize, &data[size - blockSize], &twiddles[tableSize - (blockSize >> 1)]);
    fftsg_cftfx41(blockSize, &data[size - blockSize], tableSize, twiddles);
}
