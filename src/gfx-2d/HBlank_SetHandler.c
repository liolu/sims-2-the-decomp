/* compiler: 1.2/sp2p3  */
#include "m2c.h"
#include "nds_regs.h"

s32 GX_HBlankIntr(M2C_UNK);
M2C_UNK OS_EnableIrqMask(M2C_UNK);
M2C_UNK OS_SetIrqFunction(M2C_UNK, M2C_UNK *);
M2C_UNK OS_EnableInterrupts(M2C_UNK, u16);
M2C_UNK OS_DisableInterrupts();
extern s32 gHBlankCallback;
extern M2C_UNK HBlank_IrqHandler;

/* Installs handler as the function called at each screen line and enables the HBlank interrupt if it was off. */
void HBlank_SetHandler(s32 handler) {
    u16 ime;

    gHBlankCallback = handler;
    if (GX_HBlankIntr(1) != 0) {
        return;
    }
    OS_DisableInterrupts();
    OS_SetIrqFunction(2, &HBlank_IrqHandler);
    OS_EnableIrqMask(2);
    ime              = *(u16 *) REG_IME;
    *(u16 *) REG_IME = 1;
    OS_EnableInterrupts(1, ime);
}
