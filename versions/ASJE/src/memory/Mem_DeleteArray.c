/* compiler: 1.2/sp2p3 */
/* func_0207b040 from projets/madagascar/src/auto/func_0207b040.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK Mem_Free();

/* Frees an array allocated by Mem_NewArray (game delete[] operator); does nothing if array is null. */
void Mem_DeleteArray(s32 array) {
    if (array == 0) {
        return;
    }
    Mem_Free();
}
