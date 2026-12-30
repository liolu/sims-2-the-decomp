/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Bg_PerspectiveUpdateEye(void);
void Bg_PerspectiveUpdateTarget(void);

/* Sets the horizontal angle of the perspective background to yaw; keepTarget chooses whether the eye or the target
 * stays fixed. */
void Bg_SetPerspectiveYaw(u8 *view, volatile s32 yaw, s32 keepTarget, s32 arg3) {
    *(s32 *) (view + 0x24) = yaw;
    if (keepTarget == 0) {
        Bg_PerspectiveUpdateTarget();
        return;
    }
    Bg_PerspectiveUpdateEye();
}
