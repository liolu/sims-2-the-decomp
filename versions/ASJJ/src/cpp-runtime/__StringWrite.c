/* compiler: 1.2/sp2p3 */
/* func_0205ea4c from projets/nintendogs-chihuahua-friends/src/auto/func_0205ea4c.c (same code in another game of this
 * workspace), reused by tools/donor_match.py */
typedef signed char s8;
typedef long s32;
typedef unsigned long u32;
typedef s32 M2C_UNK;
extern M2C_UNK __copy_mem(s32, M2C_UNK, s32);

/* MSL library function: write callback that sends formatted output to a string. */
s32 __StringWrite(void *arg0, M2C_UNK buffer, s32 count) {
    s32 temp_r3;
    s32 var_r5;
    u32 temp_r2;

    temp_r3 = (*(s32 *) ((s8 *) (arg0) + (8)));
    var_r5  = count;
    temp_r2 = (*(u32 *) ((s8 *) (arg0) + (4)));
    if ((u32) (temp_r3 + var_r5) > temp_r2) {
        var_r5 = temp_r2 - temp_r3;
    }
    __copy_mem((*(s32 *) ((s8 *) (arg0) + (0))) + temp_r3, buffer, var_r5);
    (*(s32 *) ((s8 *) (arg0) + (8))) = (s32) ((*(s32 *) ((s8 *) (arg0) + (8))) + var_r5);
    return 1;
}
