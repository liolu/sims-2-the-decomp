/* compiler: 1.2/sp2p3 */
/* func_0207b040 from projets/madagascar/src/auto/func_0207b040.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK Mem_Free();

/* Game delete operator: frees the object object if it is not null. */
void Mem_Delete(s32 object) {
    if (object == 0) {
        return;
    }
    Mem_Free();
}
