/* compiler: 1.2/sp2p3  */
#include "m2c.h"
#include "nds_regs.h"

M2C_UNK Bg_ResetAllLayers();
M2C_UNK Bg_HideLayer(M2C_UNK);
M2C_UNK Bg_StopPerspective(M2C_UNK *);
M2C_UNK Text_RestoreFont();
M2C_UNK Text_RestoreLayer();
extern M2C_UNK gPerspectiveBg;

/* Closes the credits: stops the background perspective, hides layer 3 and restores the saved text layer and font. */
void CCreditsMenu_Stop(void) {
    Bg_StopPerspective(&gPerspectiveBg);
    *(s32 *) REG_DISPCNT_SUB &= ~0x2000;
    Bg_HideLayer(3);
    Text_RestoreLayer();
    Text_RestoreFont();
    Bg_ResetAllLayers();
}
