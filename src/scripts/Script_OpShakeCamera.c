/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Camera_StartShake(M2C_UNK *, u16, u16, u8, s32);
extern M2C_UNK gCamera;

/* Script command 0x26: shakes the camera for p0 seconds (60 frames each) with amplitude p2 and plays sound 9. */
void Script_OpShakeCamera(s32 context, void *params) {
    Camera_StartShake(&gCamera, (u16) (M2C_FIELD(params, u16 *, 0) * 0x3C), M2C_FIELD(params, u16 *, 2),
                      M2C_FIELD(params, u8 *, 4), (s32) M2C_FIELD(params, u8 *, 5));
}
