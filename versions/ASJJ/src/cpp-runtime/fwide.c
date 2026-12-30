/* compiler: 1.2/sp2p3 */
/* func_02078030 from projets/club-house-games/src/auto/func_02078030.c (same code in another game of this workspace), reused
 * by tools/donor_match.py */
typedef signed char s8;
typedef long s32;
typedef unsigned long u32;

/* MSL C library function: sets or queries the orientation of a stream. */
s32 fwide(void *file, s32 mode) {
    s32 temp_r3;
    s32 var_r1;
    u32 temp_r2;

    var_r1 = mode;
    if ((file == ((void *) 0)) || (temp_r3 = (*(s32 *) ((s8 *) (file) + (4))), (((u32) (temp_r3 << 0x16) >> 0x1D) == 0))) {
        return 0;
    }
    temp_r2 = (u32) (temp_r3 << 0x14) >> 0x1E;
    switch (temp_r2) {
        case 2:
            var_r1 = 1;
            break;
        case 0:
            if (var_r1 > 0) {
                (*(s32 *) ((s8 *) (file) + (4))) = (s32) ((temp_r3 & ~0xC00) | 0x800);
            } else if (var_r1 < 0) {
                (*(s32 *) ((s8 *) (file) + (4))) = (s32) ((temp_r3 & ~0xC00) | 0x400);
            }
            break;
        case 1:
            var_r1 = -1;
            break;
    }
    return var_r1;
}
