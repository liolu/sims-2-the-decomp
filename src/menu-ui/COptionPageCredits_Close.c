/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"
#include "nds_regs.h"

M2C_UNK Bg_HideLayer(M2C_UNK);
M2C_UNK Bg_ShowLayer(M2C_UNK);
M2C_UNK Bg_StopPerspective(M2C_UNK *);
M2C_UNK Text_RestoreFont();
M2C_UNK Text_RestoreLayer();
extern M2C_UNK gPerspectiveBg;

/* Closes the options credits page: stops the perspective and the window, hides layer 3 and restores the previous
 * text layer and font. */
void COptionPageCredits_Close(COptionPageCredits *self) {
    void *title;

    title                      = self->titleActor;
    M2C_FIELD(title, s32 *, 4) = (s32) (M2C_FIELD(title, s32 *, 4) & ~1);
    Bg_StopPerspective(&gPerspectiveBg);
    *(s32 *) REG_DISPCNT_SUB &= ~0x2000;
    Bg_HideLayer(3);
    Text_RestoreLayer();
    Text_RestoreFont();
    Bg_ShowLayer(0);
}
