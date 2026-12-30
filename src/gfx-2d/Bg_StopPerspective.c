/* compiler: 1.2/sp2p3  */
#include "m2c.h"
#include "nds_regs.h"

M2C_UNK GX_HBlankIntr(M2C_UNK);
M2C_UNK OS_DisableIrqMask(M2C_UNK);
M2C_UNK OS_SetIrqFunction(M2C_UNK, M2C_UNK *);
extern s32 gHBlankCallback;
extern M2C_UNK HBlank_IrqHandler;

/* Stops the background perspective effect and hands the HBlank interrupt back to its other user, if any. */
void Bg_StopPerspective(void *view) {
    M2C_FIELD(view, s8 *, 0x30) = 0;
    if (gHBlankCallback == 0) {
        GX_HBlankIntr(0);
        OS_DisableIrqMask(2);
        *(u16 *) REG_DISPSTAT &= ~0x10;
        return;
    }
    OS_SetIrqFunction(2, &HBlank_IrqHandler);
}
