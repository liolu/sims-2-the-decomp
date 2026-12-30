/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 TP_GetUserInfo(s16 *);
void TP_SetCalibrateParam(s16 *);

/* Calibrates the touch screen with the console settings, or with default values if they are missing. */
void Stylus_Init(u8 *stylus) {
    s16 calibration[4];

    if (((u32) (stylus[0] << 31)) >> 31 != 0) {
        return;
    }
    if (TP_GetUserInfo(calibration) == 0) {
        calibration[0] = 0x3B6;
        calibration[1] = 0x331;
        calibration[2] = 0xE35;
        calibration[3] = 0x12E6;
    }
    TP_SetCalibrateParam(calibration);
    stylus[0] = (stylus[0] & ~1) | 1;
}
