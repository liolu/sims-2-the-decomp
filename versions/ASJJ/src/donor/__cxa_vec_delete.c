/* compiler: 1.2/sp2p3  */
/* func_0200e40c from children-of-mana/src/auto/func_0200e40c.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef signed char s8;
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK Mem_DeleteArray();
extern M2C_UNK __cxa_vec_dtor();

/* MSL C++ runtime function: destroys and frees a C++ array. */
void __cxa_vec_delete(void *array, M2C_UNK elemSize, s32 padding, s32 destructor) {
    if (array == ((void *) 0)) {
        return;
    }
    if (destructor != 0) {
        __cxa_vec_dtor(array, (*(s32 *) ((s8 *) (array) + (-4))), elemSize);
    }
    Mem_DeleteArray(array - padding);
}
