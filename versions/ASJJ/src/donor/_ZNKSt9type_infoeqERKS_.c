/* compiler: 1.2/sp2p3  */
/* func_020b5660 from pokemon-dash/src/auto/func_020b5660.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef signed char s8;
typedef long s32;
extern s32 strcmp(s32, s32);

/* MSL C++ runtime: std::type_info equality operator. */
s32 _ZNKSt9type_infoeqERKS_(void *self, void *other) {
    if ((self == other) || (strcmp((*(s32 *) ((s8 *) (self) + (4))), (*(s32 *) ((s8 *) (other) + (4)))) == 0)) {
        return 1;
    }
    return 0;
}
