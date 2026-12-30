#include "m2c.h"

M2C_UNK CActorSprite_SetFrame(M2C_UNK, M2C_UNK);

/* Shows the released arrow again (frame 0) when the stylus leaves the screen. */
void CArrowButton_OnTouchEnd(M2C_UNK button) {
    CActorSprite_SetFrame(button, 0);
}
