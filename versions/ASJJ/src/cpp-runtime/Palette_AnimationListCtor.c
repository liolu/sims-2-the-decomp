/* compiler: 1.2/sp2p3 */
/* func_02038c34 from projets/madagascar/src/auto/func_02038c34.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK CListManager_CtorStatic();

/* Static constructor of a list of palette animations, a simple call to the CListManager constructor. */
s32 Palette_AnimationListCtor(s32 list) {
    CListManager_CtorStatic();
    return list;
}
