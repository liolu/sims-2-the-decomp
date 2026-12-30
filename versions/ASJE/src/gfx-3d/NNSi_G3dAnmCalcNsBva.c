/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Writes into visible whether node node is visible at the current frame of animation anmObj. */
void NNSi_G3dAnmCalcNsBva(s32 *visible, void *anmObj, s32 node) {
    u32 temp_r2;
    void *temp_lr;

    temp_lr  = M2C_FIELD(anmObj, void **, 8);
    temp_r2  = (((s32) M2C_FIELD(anmObj, s32 *, 0) >> 0xC) * M2C_FIELD(temp_lr, u16 *, 6)) + node;
    *visible = M2C_FIELD((temp_lr + ((temp_r2 >> 5) * 4)), s32 *, 0xC) & (1 << (temp_r2 & 0x1F));
}
