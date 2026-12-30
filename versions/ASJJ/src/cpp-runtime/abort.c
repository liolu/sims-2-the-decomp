/* compiler: 1.2/sp2p3 */
/* func_02073114 from projets/madagascar/src/auto/func_02073114.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern void exit(M2C_UNK);
extern void raise(M2C_UNK);
extern s32 data_0214912c;

/* MSL C library function: aborts the program. */
void abort(void) {
    raise(1);
    data_0214912c = 1;
    exit(1);
}
