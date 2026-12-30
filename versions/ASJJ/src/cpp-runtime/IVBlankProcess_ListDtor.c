/* compiler: 1.2/sp2p3 */
/* func_02038c34 from projets/madagascar/src/auto/func_02038c34.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK CListManager_Dtor();

/* Static destructor of the list of VBlank processes, a simple call to the CListManager destructor. */
s32 IVBlankProcess_ListDtor(s32 list) {
    CListManager_Dtor();
    return list;
}
