/* func_02001634 from projets/rayman-rr/src/auto/func_02001634.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef long s32;

/* MSL library function: searches memory backwards for a byte. */
u8 *__memrchr(s32 source, s32 value, s32 length) {
    u8 c;
    u8 *p;

    c = value;
    p = (u8 *) source + length;
    while (length != 0) {
        p -= 1;
        if (*p == c) {
            return p;
        }
        length -= 1;
    }
    return ((void *) 0);
}
