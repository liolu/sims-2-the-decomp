/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* __rounddec from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/MSL/src/ansi_fp.c (license: none), reused by
 * tools/donor_match.py */
typedef struct decimal {
    char sgn;
    char unused;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[32];
        unsigned char unused;
    } sig;
} decimal;
extern int __must_round(const decimal *d, int digits);
extern void __dorounddecup(decimal *d, int digits);
extern void __rounddec(decimal *d, int digits);
int __must_round(const decimal *d, int digits);
void __dorounddecup(decimal *d, int digits);

/* MSL library function: rounds the decimal number d to digits digits. */
void __rounddec(decimal *d, int digits) {
    if (digits > 0 && digits < d->sig.length) {
        int round     = __must_round(d, digits);
        d->sig.length = digits;
        if (round >= 0) {
            __dorounddecup(d, digits);
        }
    }
}
