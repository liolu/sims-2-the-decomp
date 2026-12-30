/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_0211534c from projets/resident-evil-deadly-silence/src/donor/func_0211534c.c (same code in another game of this
 * workspace), reused by tools/donor_match.py */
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
typedef struct decform {
    char style;
    char unused;
    short digits;
} decform;
extern void __num2dec(const decform *f, double x, decimal *d);
extern void __rounddec(decimal *d, int digits);
extern void __num2dec_internal(decimal *d, double x);
extern void __rounddec(decimal *d, int digits);
extern void __num2dec_internal(decimal *d, double x);

/* MSL library function: converts the double x to decimal form d using the format form. */
void __num2dec(const decform *form, double x, decimal *d) {
    short digits = form->digits;
    int i;

    __num2dec_internal(d, x);

    if (d->sig.text[0] > 9) {
        return;
    }

    if (digits > 32) {
        digits = 32;
    }

    __rounddec(d, digits);

    while (d->sig.length < digits) {
        d->sig.text[d->sig.length++] = 0;
    }

    d->exp -= d->sig.length - 1;

    for (i = 0; i < d->sig.length; i++) {
        d->sig.text[i] += '0';
    }
}
