/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"
extern u32 OS_GetIrqFunction(u32);
extern void IVBlankProcess_BaseDtor(void *);
extern void Mem_Delete(void *);
extern void GX_HBlankIntr(s32);
extern void OS_DisableIrqMask(s32);
extern u8 IHBlankEffect_vtable;
extern u8 CHBlankHeatWave_vtable;
extern s32 gHBlankEffect;
extern s32 gHBlankCallback;
extern u8 HBlank_IrqHandler;

/* Stops the heat effect (HBlank interrupt, window, scroll reset to 0) and frees its memory. */
void **CHBlankHeatWave_DeletingDtor(void **self) {
    u32 irqHandler;

    *self      = (void *) &CHBlankHeatWave_vtable;
    irqHandler = OS_GetIrqFunction(2);
    if (irqHandler == (u32) &HBlank_IrqHandler) {
        GX_HBlankIntr(0);
        OS_DisableIrqMask(2);
        *(u16 *) REG_DISPSTAT &= ~0x10;
    }
    gHBlankCallback = 0;
    gHBlankEffect   = 0;
    *(s32 *) REG_DISPCNT &= ~0x2000;
    *(s16 *) REG_BG0HOFS = 0;
    *self                = (void *) &IHBlankEffect_vtable;
    IVBlankProcess_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
