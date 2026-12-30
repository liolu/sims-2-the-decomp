/* compiler: 1.2/sp2p3 -O4,s */
#include "m2c.h"

extern void NNS_G3dGlbLightColor(s32, u16);
extern void NNS_G3dGlbLightVector(s32, s16, s16, s16);

typedef struct Func020bc86cLight {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u16 unk_0C;
    u8 unk_0E;
    u8 unk_0F;
} Func020bc86cLight;

typedef struct Func020bc86cObj {
    u8 unk_000[0x1C0];
    Func020bc86cLight unk_1C0[4];
} Func020bc86cObj;

/* Sends to the hardware the direction and color of each active light among the 4 (0x10-byte entries at +0x1C0). */
void Render3D_ApplyLights(Func020bc86cObj *renderer) {
    s32 i;
    u16 *lightColor;

    lightColor = &renderer->unk_1C0[0].unk_0C;
    for (i = 0; i < 4; i++) {
        if (renderer->unk_1C0[i].unk_0E == 1) {
            NNS_G3dGlbLightVector(i, (s16) renderer->unk_1C0[i].unk_00, (s16) renderer->unk_1C0[i].unk_04,
                                  (s16) renderer->unk_1C0[i].unk_08);
            NNS_G3dGlbLightColor(i, *lightColor);
        }
        lightColor += 8;
    }
}
