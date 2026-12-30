/* compiler: 1.2/sp2p3 -O4,s */
#include "m2c.h"

extern void NNS_G3dGlbLightColor(s32, u16);
extern void NNS_G3dGlbLightVector(s32, s16, s16, s16);

/* Sends to the hardware the direction and color of each active light among the 4 (0x10-byte entries at +0x1C0). */
void Render3D_ApplyLights(s32 renderer) {
    s32 var_r5;
    u16 *var_r4;
    void *temp_r3;

    var_r4 = (u16 *) (renderer + 0x1CC);
    var_r5 = 0;
    do {
        temp_r3 = (void *) (renderer + (var_r5 * 0x10));
        if (*(u8 *) ((char *) temp_r3 + 0x1CE) == 1) {
            NNS_G3dGlbLightVector(var_r5, (s16) * (s32 *) ((char *) temp_r3 + 0x1C0),
                                  (s16) * (s32 *) ((char *) temp_r3 + 0x1C4), (s16) * (s32 *) ((char *) temp_r3 + 0x1C8));
            NNS_G3dGlbLightColor(var_r5, *var_r4);
        }
        var_r5 += 1;
        var_r4 = (u16 *) ((char *) var_r4 + 0x10);
    } while (var_r5 < 4);
}
