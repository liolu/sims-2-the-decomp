/* compiler: 1.2/sp2p3  */
#include "m2c.h"
#include "nds_regs.h"

M2C_UNK GX_HBlankIntr(M2C_UNK);
M2C_UNK OS_EnableIrqMask(M2C_UNK);
M2C_UNK OS_SetIrqFunction(M2C_UNK, M2C_UNK *);
M2C_UNK OS_EnableInterrupts(M2C_UNK, u16);
extern s32 gBgPerspectiveLines;
extern s32 data_027e1100;
extern M2C_UNK Bg_PerspectiveHBlank;

/* Starts the background perspective effect with the default HBlank routine Bg_PerspectiveHBlank. */
void Bg_StartPerspective(void *view) {
    u16 ime;

    M2C_FIELD(view, s8 *, 0x30) = 1;
    gBgPerspectiveLines         = M2C_FIELD(view, s32 *, 0x28);
    data_027e1100               = M2C_FIELD(view, s32 *, 0x2C);
    GX_HBlankIntr(1);
    OS_SetIrqFunction(2, &Bg_PerspectiveHBlank);
    OS_EnableIrqMask(2);
    ime              = *(u16 *) REG_IME;
    *(u16 *) REG_IME = 1;
    OS_EnableInterrupts(1, ime);
    *(u16 *) REG_DISPSTAT |= 0x10;
}
