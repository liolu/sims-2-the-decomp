#include "m2c.h"

M2C_UNK CActorSprite_SetFrame(M2C_UNK, M2C_UNK);

/* End of the touch on an arrow of the Goals tab: restores its normal image (0). */
void GPMenu_CArrowButton_OnTouchEnd(M2C_UNK arg0) {
    CActorSprite_SetFrame(arg0, 0);
}
