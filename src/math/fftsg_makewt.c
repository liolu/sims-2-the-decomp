/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

s32 _fdiv(s32, s32);
s32 _fflt(s32);
s32 _fmul(s32, s32);
double _f2d(s32);
double cos(double);
double sin(double);
s32 _d2f(double);
s32 _ffix(s32);
s64 _ll_sdiv(s64, s64);

static inline s32 fx_cos(s32 x) {
    return _ffix(_fmul(0x4B800000, _d2f(cos(_f2d(x)))));
}

static inline s32 fx_sin(s32 x) {
    return _ffix(_fmul(0x4B800000, _d2f(sin(_f2d(x)))));
}

/* Computes the FFT rotation table for size size into twiddles and records that size in workArea. 8.24 fixed point
 * Ooura library. */
void fftsg_makewt(s32 size, s32 *workArea, s32 *twiddles) {
    s32 j, nwh, nw0, nw1;
    s32 delta, wn4r, d3, x;
    s32 wk1r, wk1i, wk3r, wk3i;

    workArea[0] = size;
    workArea[1] = 1;
    if (size > 2) {
        nwh         = size >> 1;
        delta       = _fdiv(0x3F490FDB, _fflt(nwh));
        wn4r        = fx_cos(_fmul(delta, _fflt(nwh)));
        twiddles[0] = 0x1000000;
        twiddles[1] = wn4r;
        if (nwh >= 4) {
            twiddles[2] = _ll_sdiv(0x800000000000LL, fx_cos(_fmul(0x40000000, delta)));
            twiddles[3] = _ll_sdiv(0x800000000000LL, fx_cos(_fmul(0x40C00000, delta)));
        }
        j = 4;
        if (j < nwh) {
            d3 = _fmul(0x40400000, delta);
            do {
                x                       = _fmul(delta, _fflt(j));
                twiddles[j]             = fx_cos(x);
                twiddles[(u32) (j + 1)] = fx_sin(x);
                x                       = _fmul(d3, _fflt(j));
                twiddles[(u32) (j + 2)] = fx_cos(x);
                twiddles[(u32) (j + 3)] = fx_sin(x);
                j += 4;
            } while (j < nwh);
        }
        nw0 = 0;
        while (nwh > 2) {
            nw1 = nw0 + nwh;
            nwh >>= 1;
            twiddles[nw1]             = 0x1000000;
            twiddles[(u32) (nw1 + 1)] = wn4r;
            if (nwh >= 4) {
                wk1r                      = twiddles[(u32) (nw0 + 4)];
                wk3r                      = twiddles[(u32) (nw0 + 6)];
                twiddles[(u32) (nw1 + 2)] = _ll_sdiv(0x800000000000LL, wk1r);
                twiddles[(u32) (nw1 + 3)] = _ll_sdiv(0x800000000000LL, wk3r);
            }
            for (j = 4; j < nwh; j += 4) {
                wk1r                          = twiddles[(u32) (nw0 + 2 * j)];
                wk1i                          = twiddles[(u32) (nw0 + 2 * j + 1)];
                wk3r                          = twiddles[(u32) (nw0 + 2 * j + 2)];
                wk3i                          = twiddles[(u32) (nw0 + 2 * j + 3)];
                twiddles[(u32) (nw1 + j)]     = wk1r;
                twiddles[(u32) (nw1 + j + 1)] = wk1i;
                twiddles[(u32) (nw1 + j + 2)] = wk3r;
                twiddles[(u32) (nw1 + j + 3)] = wk3i;
            }
            nw0 = nw1;
        }
    }
}
