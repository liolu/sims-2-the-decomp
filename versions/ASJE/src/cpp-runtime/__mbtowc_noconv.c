/* func_020726c0 from projets/club-house-games/src/auto/func_020726c0.c (same code in another game of this workspace), reused
 * by tools/donor_match.py */
typedef unsigned char u8;
typedef short s16;
typedef long s32;

/* MSL library function: converts one byte to a wide character without any encoding conversion. */
s32 __mbtowc_noconv(s16 *wideChar, u8 *source, s32 maxBytes) {
    if (source == ((void *) 0)) {
        return 0;
    }
    if (maxBytes == 0) {
        return -1;
    }
    if (wideChar != ((void *) 0)) {
        *wideChar = (s16) *source;
    }
    if (*source == 0) {
        return 0;
    }
    return 1;
}
