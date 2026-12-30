/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */

extern unsigned short gTpWork[];
extern int data_02147fe4[];
struct V4 {
    unsigned short a, b, c, d;
};

/* Library function (stylus): converts a raw touch sample to screen coordinates, clamped to 0-255 and 0-191. */
void TP_GetCalibratedPoint(struct V4 *disp, struct V4 *raw) {
    int *calib;
    int coord;
    if (gTpWork[0x18] == 0) {
        *disp = *raw;
        return;
    }
    calib   = data_02147fe4;
    disp->c = raw->c;
    disp->d = raw->d;
    if (raw->c == 0) {
        disp->a = 0;
        disp->b = 0;
        return;
    }
    disp->a = (int) (((long long) calib[2] * ((long long) (raw->a << 2) - (long long) calib[0])) >> 22);
    coord   = (short) disp->a;
    if (coord < 0) {
        disp->a = 0;
    } else if (coord > 0xff) {
        disp->a = 0xff;
    }
    disp->b = (int) (((long long) calib[5] * ((long long) (raw->b << 2) - (long long) calib[3])) >> 22);
    coord   = (short) disp->b;
    if (coord < 0) {
        disp->b = 0;
        return;
    }
    if (coord > 0xbf) {
        disp->b = 0xbf;
    }
}
