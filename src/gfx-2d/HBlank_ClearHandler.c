/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"
s32 OS_GetIrqFunction(M2C_UNK);
M2C_UNK GX_HBlankIntr(M2C_UNK);
M2C_UNK OS_DisableIrqMask(M2C_UNK);
extern s32 gHBlankEffect;
extern s32 gHBlankCallback;
extern M2C_UNK HBlank_IrqHandler;

/* Removes the function called at each line and disables the HBlank interrupt if the game still handles it. */
void HBlank_ClearHandler(void) {
    s32 h;
    h = OS_GetIrqFunction(2);
    if (h == (s32) &HBlank_IrqHandler) {
        GX_HBlankIntr(0);
        OS_DisableIrqMask(2);
        *(u16 *) REG_DISPSTAT &= ~0x10;
    }
    gHBlankCallback = 0;
    gHBlankEffect   = 0;
}
