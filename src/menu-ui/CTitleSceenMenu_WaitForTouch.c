/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK Bg_HideLayer(M2C_UNK);
M2C_UNK Bg_SetPriority(M2C_UNK, M2C_UNK);
M2C_UNK Sound_Play(s32);
extern u8 *gStylus;
extern s32 gScreen;

/* State 0 of the title screen: waits for a screen touch, plays sound 0x159, hides the prompt and goes to state 1
 * (+0x25). */
void CTitleSceenMenu_WaitForTouch(CTitleSceenMenu *self) {
    if (((u32) (*gStylus << 0x1D) >> 0x1F) != 0) {
        self->timer = (u8) (self->timer + 1);
        Sound_Play(0x159);
        self->timer = 0U;
        self->state = (u8) (self->state + 1);
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        Bg_HideLayer(2);
        Bg_SetPriority(1, 1);
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        return;
    }
    self->timer = 0U;
}
