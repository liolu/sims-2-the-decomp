/* compiler: 2.0/sp1p5  */
/* func_020c42dc from projets/lego-star-wars-ii-the-original-trilogy/src/auto/func_020c42dc.c (same code in another game of
 * this workspace), reused by tools/donor_match.py */
typedef unsigned char u8;
typedef long s32;
typedef s32 M2C_UNK;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Blk;
typedef struct {
    u8 pad[0xFC];
    s32 fc;
} G;
extern G NNS_G3dGlb;
extern M2C_UNK data_027e1eec;

/* Copies the base translation of the 3D scene (x, y, z in fx32) into data_027e1eec and marks the computed matrices
 * as outdated. */
void NNS_G3dGlbSetBaseTrans(Blk *trans) {
    *(Blk *) &data_027e1eec = *trans;
    NNS_G3dGlb.fc &= ~0xA4;
}
