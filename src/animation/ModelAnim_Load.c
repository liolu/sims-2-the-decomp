/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020b9a24Obj {
    u8 unk_00[0x68];
    s32 unk_68;
    u8 unk_6C[0x40];
    u16 unk_AC;
    s16 unk_AE;
} Func020b9a24Obj;

M2C_UNK Model_Load();

/* Loads model model and attaches the animation table animTable to it (animCount entries of 6 bytes: id, file). */
void ModelAnim_Load(Func020b9a24Obj *anim, s32 model, s32 animTable, s16 animCount) {
    Model_Load();
    anim->unk_AE = animCount;
    anim->unk_68 = animTable;
    anim->unk_AC |= 0x10;
}
