/* compiler: 1.2/sp2p3 */
/* func_020730c0 from projets/madagascar/src/auto/func_020730c0.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK __exit(M2C_UNK);
extern M2C_UNK __destroy_global_chain();
extern M2C_UNK (*data_02149124)();
extern s32 data_0214912c;

/* MSL C library function: exits the program. */
void exit(M2C_UNK status) {
    if (data_0214912c == 0) {
        __destroy_global_chain();
        if (data_02149124 != ((void *) 0)) {
            data_02149124();
            data_02149124 = ((void *) 0);
        }
    }
    __exit(status);
}
