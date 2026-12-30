/* compiler: 1.2/sp2p3  */
/* func_0203f878 from sims-2-the/src/auto/func_0203f878.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef long s32;
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32);
};
extern "C" {
extern s32 gScreen;
extern u8 gPaletteAnims[];

/* Removes palette animation anim from the list of the current screen and returns it. */
s32 Palette_StopAnimation(s32 anim) {
    VA *list = (VA *) (gPaletteAnims + gScreen * 0x34);
    list->f3(anim);
    return anim;
}
}
