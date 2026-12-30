/* compiler: 1.2/sp2p3 */
/* func_02108448 from projets/sims-2-the/src/auto/func_02108448.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern s32 fwrite(M2C_UNK, M2C_UNK, s32, s32);

/* MSL library function: write callback that sends formatted output to a file. */
s32 __FileWrite(s32 file, M2C_UNK buffer, s32 count) {
    s32 var_r5;

    var_r5 = file;
    if (count != fwrite(buffer, 1, count, var_r5)) {
        var_r5 = 0;
    }
    return var_r5;
}
