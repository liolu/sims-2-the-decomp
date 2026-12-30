/* compiler: 1.2/sp3 */
#include "m2c.h"

/* Puts the results of a forward FFT of size size back in order (bit reversal); indexTable = index table, data =
 * data. 8.24 fixed point Ooura library. */
void fftsg_bitrv2(s32 size, s32 *indexTable, s32 *data) {
    s32 i, jj, j, j1, k, k1, l, m, m2;
    s32 xr, xi, yr, yi;

    indexTable[0] = 0;
    l             = size;
    m             = 1;
    while ((m << 3) < l) {
        l >>= 1;
        for (i = 0; i < m; i++) {
            indexTable[(u32) (m + i)] = indexTable[i] + l;
        }
        m <<= 1;
    }
    m2 = 2 * m;
    if ((m << 3) == l) {
        for (k = 0; k < m; k++) {
            j = 0;
            if (j < k) {
                jj = 0; /* 2 * j */
                do {
                    j1                   = jj + indexTable[k];
                    k1                   = 2 * k + indexTable[j];
                    xr                   = data[j1];
                    xi                   = data[(u32) (j1 + 1)];
                    yr                   = data[k1];
                    yi                   = data[(u32) (k1 + 1)];
                    data[j1]             = yr;
                    data[(u32) (j1 + 1)] = yi;
                    data[k1]             = xr;
                    data[(u32) (k1 + 1)] = xi;
                    j1 += m2;
                    k1 += 2 * m2;
                    xr                   = data[j1];
                    xi                   = data[(u32) (j1 + 1)];
                    yr                   = data[k1];
                    yi                   = data[(u32) (k1 + 1)];
                    data[j1]             = yr;
                    data[(u32) (j1 + 1)] = yi;
                    data[k1]             = xr;
                    data[(u32) (k1 + 1)] = xi;
                    j1 += m2;
                    k1 -= m2;
                    xr                   = data[j1];
                    xi                   = data[(u32) (j1 + 1)];
                    yr                   = data[k1];
                    yi                   = data[(u32) (k1 + 1)];
                    data[j1]             = yr;
                    data[(u32) (j1 + 1)] = yi;
                    data[k1]             = xr;
                    data[(u32) (k1 + 1)] = xi;
                    j1 += m2;
                    k1 += 2 * m2;
                    xr                   = data[j1];
                    xi                   = data[(u32) (j1 + 1)];
                    yr                   = data[k1];
                    yi                   = data[(u32) (k1 + 1)];
                    data[j1]             = yr;
                    data[(u32) (j1 + 1)] = yi;
                    data[k1]             = xr;
                    data[(u32) (k1 + 1)] = xi;
                    jj += 2;
                    j++;
                } while (j < k);
            }
            j1                   = 2 * k + m2 + indexTable[k];
            k1                   = j1 + m2;
            xr                   = data[j1];
            xi                   = data[(u32) (j1 + 1)];
            yr                   = data[k1];
            yi                   = data[(u32) (k1 + 1)];
            data[j1]             = yr;
            data[(u32) (j1 + 1)] = yi;
            data[k1]             = xr;
            data[(u32) (k1 + 1)] = xi;
        }
    } else {
        for (k = 1; k < m; k++) {
            for (j = 0; j < k; j++) {
                j1                   = 2 * j + indexTable[k];
                k1                   = 2 * k + indexTable[j];
                xr                   = data[j1];
                xi                   = data[(u32) (j1 + 1)];
                yr                   = data[k1];
                yi                   = data[(u32) (k1 + 1)];
                data[j1]             = yr;
                data[(u32) (j1 + 1)] = yi;
                data[k1]             = xr;
                data[(u32) (k1 + 1)] = xi;
                j1 += m2;
                k1 += m2;
                xr                   = data[j1];
                xi                   = data[(u32) (j1 + 1)];
                yr                   = data[k1];
                yi                   = data[(u32) (k1 + 1)];
                data[j1]             = yr;
                data[(u32) (j1 + 1)] = yi;
                data[k1]             = xr;
                data[(u32) (k1 + 1)] = xi;
            }
        }
    }
}
