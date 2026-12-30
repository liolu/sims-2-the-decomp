/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

extern u8 data_027e11a0;
extern u8 data_027e1ec8;
typedef struct {
    u32 a[63];
    u32 f;
} S1E;
extern S1E NNS_G3dGlb;
extern u8 gVec3Zero;
extern u8 gVec3One;

void NNS_G3dInit(void);
void NNS_G3dGeUseFastDma(s32 a);
void G3_Shininess(void *a);
void GX_DispOn(void);
void NNS_G3dGeSetBuffer(void *a);
void OS_DisableIrqMask(s32 a);
void NNS_GfdInitVramTransferManager(void *a, s32 b);
void OS_EnableIrqMask(s32 a);
void Render3D_SetVramMode(void *a, s32 b, s32 c);
void MTX_Identity33_(void *a);
void NNS_G3dGlbSetBaseTrans(void *a);
void NNS_G3dGlbSetBaseScale(void *a);
void NNS_G3dGlbLightVector(s32 a, s32 b, s32 c, s32 d);
void NNS_G3dGlbLightColor(s32 a, s32 b);
void G3X_SetClearColor(s32 a, s32 b, s32 c, s32 d, s32 e);

/* Starts the 3D engine at game launch: NitroSystem, shininess, antialiasing, blending, 4 lights, clear color and
 * video mode 4. */
void Render3D_Init(u8 *renderer) {
    u8 shineTable[0x204];
    u8 i;
    u8 *p;

    NNS_G3dInit();
    NNS_G3dGeUseFastDma(1);
    p = shineTable;
    i = 0;
    do {
        p[i] = (u8) (i * 2 + 1);
        i    = i + 1;
    } while (i < 0x7f);
    p[0x7f] = 0xff;
    G3_Shininess(shineTable);

    {
        volatile u16 *r60                  = (volatile u16 *) REG_DISP3DCNT;
        *r60                               = *r60 & 0xFFFFCFFD;
        *r60                               = (*r60 & ~0x3000) | 0x10;
        *(volatile u16 *) REG_BLDCNT       = 0;
        *(volatile u32 *) REG_SWAP_BUFFERS = 3;
        *r60                               = *r60 & 0xCFFB;
        *r60                               = (*r60 & ~0x3000) | 0x8;
        *(volatile u32 *) REG_VIEWPORT     = 0xBFFF0000;
    }
    GX_DispOn();
    *(volatile u32 *) REG_DISPCNT_SUB = *(volatile u32 *) REG_DISPCNT_SUB | 0x10000;
    NNS_G3dGeSetBuffer(&data_027e11a0);
    OS_DisableIrqMask(1);
    NNS_GfdInitVramTransferManager(renderer + 0x600, 0x18);
    OS_EnableIrqMask(1);
    Render3D_SetVramMode(renderer, 4, 0);
    MTX_Identity33_(&data_027e1ec8);
    NNS_G3dGlb.f = NNS_G3dGlb.f & 0xFFFFFF5B;
    NNS_G3dGlbSetBaseTrans(&gVec3Zero);
    NNS_G3dGlbSetBaseScale(&gVec3One);
    NNS_G3dGlbLightVector(0, 0, 0xFFFFF001, 0);
    NNS_G3dGlbLightColor(0, 0x7C00);
    NNS_G3dGlbLightVector(1, 0, 0, 0xFFF);
    NNS_G3dGlbLightColor(1, 0x1F);
    NNS_G3dGlbLightVector(2, -0xB50, 0, -0xB50);
    NNS_G3dGlbLightColor(2, 0x3E0);
    NNS_G3dGlbLightVector(3, 0xB50, 0, -0xB50);
    NNS_G3dGlbLightColor(3, 0x13FF);
    G3X_SetClearColor(0, 0x1F, 0x7FFF, 0x3F, 1);
}
