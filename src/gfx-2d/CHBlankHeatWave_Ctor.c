/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"
#include "nds_regs.h"

M2C_UNK Mem_Set(void *, M2C_UNK, M2C_UNK);
M2C_UNK IVBlankProcess_Ctor(void *, M2C_UNK, M2C_UNK);
s32 GX_HBlankIntr(M2C_UNK);
M2C_UNK OS_EnableIrqMask(M2C_UNK);
M2C_UNK OS_SetIrqFunction(M2C_UNK, M2C_UNK *);
M2C_UNK OS_EnableInterrupts(M2C_UNK, u16);
M2C_UNK OS_DisableInterrupts();
extern M2C_UNK IHBlankEffect_vtable;
extern M2C_UNK CHBlankHeatWave_vtable;
extern void *gHBlankEffect;
extern M2C_UNK *gHBlankCallback;
extern M2C_UNK CHBlankHeatWave_OnHBlank;
extern M2C_UNK HBlank_IrqHandler;

/* Starts the desert heat haze effect on the main screen: two empty tables, window 0 and an interrupt at each line. */
void *CHBlankHeatWave_Ctor(CHBlankHeatWave *self) {
    u16 ime;

    IVBlankProcess_Ctor(self, 0, 0);
    self->vtable       = &IHBlankEffect_vtable;
    self->vtable       = &CHBlankHeatWave_vtable;
    self->frameCounter = 0;
    Mem_Set((u8 *) self + 6, 0, 0x300);
    *(s16 *) 0x04000048 = 0x3F;
    *(s16 *) 0x0400004A = 0x36;
    *(s16 *) 0x04000040 = 0x2FE;
    *(s16 *) 0x04000044 = 0xC0;
    *(s16 *) HW_BG_PLTT = 0;
    gHBlankEffect       = (u8 *) self + 0x186;
    gHBlankCallback     = &CHBlankHeatWave_OnHBlank;
    if (GX_HBlankIntr(1) == 0) {
        OS_DisableInterrupts();
        OS_SetIrqFunction(2, &HBlank_IrqHandler);
        OS_EnableIrqMask(2);
        ime              = *(u16 *) REG_IME;
        *(u16 *) REG_IME = 1;
        OS_EnableInterrupts(1, ime);
    }
    return self;
}
