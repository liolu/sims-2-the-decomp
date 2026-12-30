/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Library function (2D planes): writes the blend control and brightness registers; a negative brightness darkens,
 * otherwise it brightens. */
void G2x_SetBlendBrightness_(void *registers, s32 planes, s32 brightness) {
    if (brightness < 0) {
        M2C_FIELD(registers, s16 *, 0) = (s16) (planes | 0xC0);
        M2C_FIELD(registers, s16 *, 4) = (s16) (0 - brightness);
        return;
    }
    M2C_FIELD(registers, s16 *, 0) = (s16) (planes | 0x80);
    M2C_FIELD(registers, s16 *, 4) = (s16) brightness;
}
