/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_021101b8 from projets/resident-evil-deadly-silence/src/donor/func_021101b8.c (same code in another game of this
 * workspace), reused by tools/donor_match.py */
extern double frexp(double x, int *eptr);
extern double ldexp(double value, int exp);
extern double scalbn(double x, int n);

/* MSL math function: multiplies x by 2 to the power n. */
double scalbn(double x, int n) {
    double value;
    int exp;

    value = frexp(x, &exp);
    exp += n;

    return ldexp(value, exp);
}
