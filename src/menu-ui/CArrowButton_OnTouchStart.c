#include "m2c.h"

M2C_UNK CActorSprite_SetFrame(M2C_UNK, M2C_UNK);

/* Shows the pressed arrow (frame 1) when the stylus touches it. */
void CArrowButton_OnTouchStart(M2C_UNK button) {
    CActorSprite_SetFrame(button, 1);
}
