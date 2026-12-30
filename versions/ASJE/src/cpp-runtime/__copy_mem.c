/* compiler: 2.0/sp1p5 -O4,p -lang c99 -ipa file -inline on,noauto */
/* func_02072814 from projets/club-house-games/src/donor/func_02072814.c (same code in another game of this workspace), reused
 * by tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned int u32;
extern void *__copy_mem(void *dest, const void *src, u32 count);

/* MSL library function: copies count bytes from src to dest. */
void *__copy_mem(void *dest, const void *src, u32 count) {
    u8 *d       = dest;
    const u8 *s = src;

    while (count != 0) {
        *d++ = *s++;
        count--;
    }
    return dest;
}
