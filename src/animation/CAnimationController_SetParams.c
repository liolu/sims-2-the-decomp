#include "m2c.h"

M2C_UNK CAnimationControllerParams_Copy(s32);

/* Sets up the play-animation controller (type 3) by copying the parameters through
 * CAnimationControllerParams_Copy. */
void CAnimationController_SetParams(s32 arg0) {
    CAnimationControllerParams_Copy(arg0 + 0x18);
}
