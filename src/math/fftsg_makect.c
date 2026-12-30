/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

s32 _fdiv(s32, s32);
s32 _fflt(s32);
s32 _fmul(s32, s32);
s32 _f2d(s32);
s32 cos(s32);
s32 sin(s32);
s32 _d2f();
s32 _ffix(s32);

/* Computes the cosine table of size arg0 into cosTable, for the real FFT and the DCT; records its size in
 * workArea. 8.24 fixed point Ooura library. */
void fftsg_makect(s32 arg0, void *workArea, s32 *cosTable) {
    s32 *ip = workArea; /* FFT work area: [0] = size of the twiddle table, [1] = size of the cosine table built here */
    s32 i;
    s32 half;
    s32 delta;
    s32 t;
    s32 angle;

    ip[1] = arg0;
    if (arg0 <= 1) {
        return;
    }
    half           = arg0 >> 1;
    delta          = _fdiv(0x3F490FDB, _fflt(half));
    t              = _fmul(delta, _fflt(half));
    t              = cos(_f2d(t));
    t              = _fmul(0x4B800000, _d2f());
    cosTable[0]    = _ffix(t);
    cosTable[half] = cosTable[0] >> 1;
    for (i = 1; i < half; i++) {
        angle              = _fmul(delta, _fflt(i));
        t                  = cos(_f2d(angle));
        t                  = _fmul(0x4B800000, _d2f());
        cosTable[i]        = _ffix(t) >> 1;
        t                  = sin(_f2d(angle));
        t                  = _fmul(0x4B800000, _d2f());
        cosTable[arg0 - i] = _ffix(t) >> 1;
    }
}
