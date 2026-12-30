/* compiler: 1.2/sp3 */
#include "m2c.h"

/* Reorders and conjugates the results of an inverse FFT of size size; indexTable = index table, data = data. 8.24
 * fixed point Ooura library. */
void fftsg_bitrv2conj(s32 size, s32 *indexTable, s32 *data) {
    s32 i, j, j1, k, k1, l, m, m2;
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
            for (j = 0; j < k; j++) {
                j1                   = 2 * j + indexTable[k];
                k1                   = 2 * k + indexTable[j];
                xr                   = data[j1];
                xi                   = -data[(u32) (j1 + 1)];
                yr                   = data[k1];
                yi                   = -data[(u32) (k1 + 1)];
                data[j1]             = yr;
                data[(u32) (j1 + 1)] = yi;
                data[k1]             = xr;
                data[(u32) (k1 + 1)] = xi;
                j1 += m2;
                k1 += 2 * m2;
                xr                   = data[j1];
                xi                   = -data[(u32) (j1 + 1)];
                yr                   = data[k1];
                yi                   = -data[(u32) (k1 + 1)];
                data[j1]             = yr;
                data[(u32) (j1 + 1)] = yi;
                data[k1]             = xr;
                data[(u32) (k1 + 1)] = xi;
                j1 += m2;
                k1 -= m2;
                xr                   = data[j1];
                xi                   = -data[(u32) (j1 + 1)];
                yr                   = data[k1];
                yi                   = -data[(u32) (k1 + 1)];
                data[j1]             = yr;
                data[(u32) (j1 + 1)] = yi;
                data[k1]             = xr;
                data[(u32) (k1 + 1)] = xi;
                j1 += m2;
                k1 += 2 * m2;
                xr                   = data[j1];
                xi                   = -data[(u32) (j1 + 1)];
                yr                   = data[k1];
                yi                   = -data[(u32) (k1 + 1)];
                data[j1]             = yr;
                data[(u32) (j1 + 1)] = yi;
                data[k1]             = xr;
                data[(u32) (k1 + 1)] = xi;
            }
            k1                   = 2 * k + indexTable[k];
            data[(u32) (k1 + 1)] = -data[(u32) (k1 + 1)];
            j1                   = k1 + m2;
            k1                   = j1 + m2;
            xr                   = data[j1];
            xi                   = -data[(u32) (j1 + 1)];
            yr                   = data[k1];
            yi                   = -data[(u32) (k1 + 1)];
            data[j1]             = yr;
            data[(u32) (j1 + 1)] = yi;
            data[k1]             = xr;
            data[(u32) (k1 + 1)] = xi;
            k1 += m2;
            data[(u32) (k1 + 1)] = -data[(u32) (k1 + 1)];
        }
    } else {
        data[1]              = -data[1];
        data[(u32) (m2 + 1)] = -data[(u32) (m2 + 1)];
        for (k = 1; k < m; k++) {
            for (j = 0; j < k; j++) {
                j1                   = 2 * j + indexTable[k];
                k1                   = 2 * k + indexTable[j];
                xr                   = data[j1];
                xi                   = -data[(u32) (j1 + 1)];
                yr                   = data[k1];
                yi                   = -data[(u32) (k1 + 1)];
                data[j1]             = yr;
                data[(u32) (j1 + 1)] = yi;
                data[k1]             = xr;
                data[(u32) (k1 + 1)] = xi;
                j1 += m2;
                k1 += m2;
                xr                   = data[j1];
                xi                   = -data[(u32) (j1 + 1)];
                yr                   = data[k1];
                yi                   = -data[(u32) (k1 + 1)];
                data[j1]             = yr;
                data[(u32) (j1 + 1)] = yi;
                data[k1]             = xr;
                data[(u32) (k1 + 1)] = xi;
            }
            k1                        = 2 * k + indexTable[k];
            data[(u32) (k1 + 1)]      = -data[(u32) (k1 + 1)];
            data[(u32) (k1 + m2 + 1)] = -data[(u32) (k1 + m2 + 1)];
        }
    }
}
