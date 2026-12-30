/* compiler: 1.2/sp2p3 */
/* func_020730c0 from projets/madagascar/src/auto/func_020730c0.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK __exit(M2C_UNK);
extern M2C_UNK __destroy_global_chain();
extern M2C_UNK (*data_021494c4)();
extern s32 data_021494cc;

/* MSL C library function: exits the program. */
void exit(M2C_UNK status) {
    if (data_021494cc == 0) {
        __destroy_global_chain();
        if (data_021494c4 != ((void *) 0)) {
            data_021494c4();
            data_021494c4 = ((void *) 0);
        }
    }
    __exit(status);
}
