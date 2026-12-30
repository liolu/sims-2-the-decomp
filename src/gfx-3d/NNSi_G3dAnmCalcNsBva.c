/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020f346cMap {
    u8 unk_00[6];
    u16 unk_06;
    u8 unk_08[4];
    u32 unk_0C[1];
} Func020f346cMap;

typedef struct Func020f346cObj {
    s32 unk_00;
    u8 unk_04[4];
    Func020f346cMap *unk_08;
} Func020f346cObj;

/* Writes into visible whether node node is visible at the current frame of animation anmObj. */
void NNSi_G3dAnmCalcNsBva(s32 *visible, Func020f346cObj *anmObj, s32 node) {
    u32 bitIndex;
    Func020f346cMap *anim;

    anim     = anmObj->unk_08;
    bitIndex = ((anmObj->unk_00 >> 0xC) * anim->unk_06) + node;
    *visible = anim->unk_0C[bitIndex >> 5] & (1 << (bitIndex & 0x1F));
}
