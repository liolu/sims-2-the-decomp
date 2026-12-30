/* compiler: 1.2/sp2p3  */
/* Palette_AnimationListsDtor from sims-2-the/src/auto/Palette_AnimationListsDtor.cpp (same code in another game of this
 * workspace), reused by tools/donor_match.py */
typedef signed char s8;
typedef unsigned char u8;
typedef long s32;
typedef struct {
    s32 v;
} W;
struct Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2(void *a);
    u8 pad[0x30];
};
extern "C" {
extern void Palette_SetAnimationTime(void *, W, s32, s32);
extern u8 gPaletteAnims[];
extern s32 gScreen;

/* Starts animation anim: output output colors, arg2 source palettes, keyTable key table, speed speed. */
void *Palette_StartAnimation(u8 *anim, s32 output, s32 arg2, s32 keyTable, s32 speed) {
    W z;

    *(s32 *) anim          = keyTable;
    *(s32 *) (anim + 4)    = output;
    *(s32 *) (anim + 8)    = arg2;
    *(s32 *) (anim + 0x10) = speed;
    *(s8 *) (anim + 0x14)  = 1;
    z.v                    = 0;
    Palette_SetAnimationTime(anim, z, 1, z.v);
    ((Obj *) (gPaletteAnims + gScreen * 0x34))->f2(anim);
    return anim;
}
}
