/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 gFxZero;
s64 _ll_sdiv(s64 num, s64 den);

/* Converts an angle code into radians in *outAngle: angleCode is 1 = 45 deg, 2 = 90 deg, 3 = 180 deg, 4 = 270 deg. */
void Script_GetAngleFromCode(s32 *outAngle, u32 angleCode) {
    volatile s32 buf[10]; // volatile: target keeps every dead frame store (sp+4..sp+0x24)
    s32 degrees;

    buf[0] = gFxZero;
    switch (angleCode) {
        case 1:
            buf[1] = 0x2D000;
            buf[5] = 0x2D000;
            buf[0] = 0x2D000;
            break;
        case 2:
            buf[2] = 0x5A000;
            buf[6] = 0x5A000;
            buf[0] = 0x5A000;
            break;
        case 3:
            buf[3] = 0xB4000;
            buf[7] = 0xB4000;
            buf[0] = 0xB4000;
            break;
        case 4:
            buf[4] = 0x10E000;
            buf[8] = 0x10E000;
            buf[0] = 0x10E000;
            break;
    }
    degrees   = buf[0];
    buf[9]    = degrees;
    *outAngle = _ll_sdiv((s64) degrees * 0x3243, 0xB4000);
}
