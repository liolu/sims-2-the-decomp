/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_020ae19c from pokemon-dash/src/auto/func_020ae19c.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned short u16;
typedef struct {
    u16 v[19];
} Big;
extern int __str2dec(Big *, void *, int);
extern int __timesdec(Big *, Big *, Big *);
extern u16 data_02139054[];
extern u16 data_02139084[];
extern u16 data_021390ac[];
extern u16 data_021390c4[];
extern u16 data_021390d4[];
extern u16 data_021390dc[];
extern u16 data_021390e4[];
extern u16 data_021390ec[];
extern u16 data_021390f4[];
extern u16 data_021390f8[];
extern u16 data_021390fc[];
extern u16 data_02139100[];
extern u16 data_02139104[];
extern u16 data_02139108[];
extern u16 data_0213910c[];
extern u16 data_02139110[];
extern u16 data_02139114[];
extern u16 data_02139118[];
extern u16 data_0213911c[];
extern u16 data_02139120[];
extern u16 data_02139124[];

/* MSL library function: computes a power of two, with exponent arg1, as a big decimal number. */
int __two_exp(Big *arg0, int arg1) {
    Big a;
    Big b;
    int t;
    switch (arg1) {
        case -64:
            return __str2dec(arg0, data_02139054, -20);
        case -53:
            return __str2dec(arg0, data_02139084, -16);
        case -32:
            return __str2dec(arg0, data_021390ac, -10);
        case -16:
            return __str2dec(arg0, data_021390c4, -5);
        case -8:
            return __str2dec(arg0, data_021390d4, -3);
        case -7:
            return __str2dec(arg0, data_021390dc, -3);
        case -6:
            return __str2dec(arg0, data_021390e4, -2);
        case -5:
            return __str2dec(arg0, data_021390ec, -2);
        case -4:
            return __str2dec(arg0, data_021390f4, -2);
        case -3:
            return __str2dec(arg0, data_021390f8, -1);
        case -2:
            return __str2dec(arg0, data_021390fc, -1);
        case -1:
            return __str2dec(arg0, data_02139100, -1);
        case 0:
            return __str2dec(arg0, data_02139104, 0);
        case 1:
            return __str2dec(arg0, data_02139108, 0);
        case 2:
            return __str2dec(arg0, data_0213910c, 0);
        case 3:
            return __str2dec(arg0, data_02139110, 0);
        case 4:
            return __str2dec(arg0, data_02139114, 1);
        case 5:
            return __str2dec(arg0, data_02139118, 1);
        case 6:
            return __str2dec(arg0, data_0213911c, 1);
        case 7:
            return __str2dec(arg0, data_02139120, 2);
        case 8:
            return __str2dec(arg0, data_02139124, 2);
        default:
            __two_exp(&a, (int) (arg1 + ((unsigned) (arg1 & 0x80000000) >> 31)) >> 1);
            __timesdec(arg0, &a, &a);
            t = arg1 & 1;
            if (t == 0) {
                return t;
            }
            b = *arg0;
            if (arg1 > 0) {
                __str2dec(&a, data_02139108, 0);
            } else {
                __str2dec(&a, data_02139100, -1);
            }
            return __timesdec(arg0, &b, &a);
    }
}
