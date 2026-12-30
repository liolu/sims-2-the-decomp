/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct V3 {
    s32 x;
    s32 y;
    s32 z;
};
struct W {
    s32 v;
};
extern "C" {
void Bg_SetPerspectiveYaw(void *, W, s32);
void Bg_SetPerspectivePosition(void *, W, W);
extern u8 gPerspectiveBg[];
extern s32 data_ov009_0214bd40;

/* Scales the player's position (v = x, y, angle) by 8, keeps it at the start of the structure and applies it to
 * the ground perspective. */
void MetalDetector_SetGroundPosition(s32 *ground, V3 v) {
    s32 scaledX;
    s32 scaledY;
    volatile s32 scratch[4];

    scaledX    = (s32) (((long long) v.x * data_ov009_0214bd40 + 0x800) >> 12);
    scratch[0] = scaledX;
    scratch[2] = scaledX;
    ground[0]  = scaledX;
    scaledY    = (s32) (((long long) v.y * data_ov009_0214bd40 + 0x800) >> 12);
    scratch[1] = scaledY;
    scratch[3] = scaledY;
    ground[1]  = scaledY;
    ground[2]  = v.z;
    Bg_SetPerspectiveYaw(gPerspectiveBg, *(W *) &v.z, 0);
    Bg_SetPerspectivePosition(gPerspectiveBg, *(W *) &ground[0], *(W *) &ground[1]);
}
}
