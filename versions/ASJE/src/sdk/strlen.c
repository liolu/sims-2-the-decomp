/* func_0207623c from projets/club-house-games/src/auto/func_0207623c.c (same code in another game of this workspace), reused
 * by tools/donor_match.py */
typedef unsigned char u8;
typedef long s32;

/* Returns the length in bytes of the string str, without the final zero. */
s32 strlen(u8 *str) {
    s32 var_r2;
    u8 *var_r0;
    u8 temp_r1;

    var_r0 = str;
    var_r2 = -1;
    do {
        temp_r1 = *var_r0;
        var_r0 += 1;
        var_r2 += 1;
    } while (temp_r1 != 0);
    return var_r2;
}
