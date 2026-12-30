/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Bg_PerspectiveUpdateEye(void);
void Bg_PerspectiveUpdateTarget(void);

/* Sets the tilt angle (+0x20) of the perspective background to pitch, keeping the eye (keepTarget = 0) or the
 * target fixed. */
void Bg_SetPerspectivePitch(u8 *view, volatile s32 pitch, s32 keepTarget, s32 arg3) {
    *(s32 *) (view + 0x20) = pitch;
    if (keepTarget == 0) {
        Bg_PerspectiveUpdateTarget();
        return;
    }
    Bg_PerspectiveUpdateEye();
}
