/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Sound_Play(s32);
void CActorSprite_SetFrame(u8 *, s32);

/* Start of touch on a panel button: plays sound 0x159 and shows the pressed frame. */
void CNavButton_OnTouchStart(u8 *self) {
    Sound_Play(0x159);
    CActorSprite_SetFrame(self, 1);
}
