/* compiler: 1.2/sp2p3 */
/* func_020736e0 from projets/madagascar/src/auto/func_020736e0.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef signed char s8;
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK data_02138d28;

/* MSL C library function: converts one wide character to a multibyte character. */
s32 wctomb(s32 dest, s32 wideChar) {
    return (*(s32(**)())((s8 *) ((*(void **) ((s8 *) (&data_02138d28) + (8)))) + (4)))(dest, wideChar);
}
