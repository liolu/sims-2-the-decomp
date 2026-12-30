/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
#include "nds_regs.h"

void G3X_SetEdgeColorTable(void *arg0);

/* Changes a 3D engine option: arg1 = 0 edges, 1 shading mode, 2 antialiasing, 3 blending, 4 alpha test, 5 to 8
 * lights 0 to 3; setting = setting. */
void Render3D_SetOption(u8 *renderer, s32 arg1, s32 setting) {
    Renderer3D *p;
    s32 enable;

    ((u8 *) p) = renderer;
    enable     = setting;
    switch (arg1) {
        case 0:
            if (((u32) (p->optionBits << 31)) >> 31 == enable) {
                return;
            }
            if (enable != 0) {
                *(volatile u16 *) REG_DISP3DCNT = (*(volatile u16 *) REG_DISP3DCNT & ~0x3000) | 0x20;
            } else {
                *(volatile u16 *) REG_DISP3DCNT = *(volatile u16 *) REG_DISP3DCNT & 0xcfdf;
            }
            if (enable != 0) {
                G3X_SetEdgeColorTable((u8 *) p + 0x1b0);
            }
            p->optionBits = (p->optionBits & ~1) | (enable & 1);
            break;
        case 1:
            if (enable == 1) {
                *(volatile u16 *) REG_DISP3DCNT = *(volatile u16 *) REG_DISP3DCNT & 0xffffcffd;
            } else {
                *(volatile u16 *) REG_DISP3DCNT = (*(volatile u16 *) REG_DISP3DCNT & 0xffffcffd) | 2;
            }
            break;
        case 2:
            if ((((u32) (p->optionBits) << 29) >> 31) == enable) {
                return;
            }
            if (enable != 0) {
                *(volatile u16 *) REG_DISP3DCNT = (*(volatile u16 *) REG_DISP3DCNT & ~0x3000) | 0x10;
            } else {
                *(volatile u16 *) REG_DISP3DCNT = *(volatile u16 *) REG_DISP3DCNT & 0xcfef;
            }
            p->optionBits = (p->optionBits & ~4) | ((enable & 1) << 2);
            break;
        case 3:
            if ((((u32) (p->optionBits) << 28) >> 31) == enable) {
                return;
            }
            if (enable != 0) {
                *(volatile u16 *) REG_DISP3DCNT = (*(volatile u16 *) REG_DISP3DCNT & ~0x3000) | 0x8;
            } else {
                *(volatile u16 *) REG_DISP3DCNT = *(volatile u16 *) REG_DISP3DCNT & 0xcff7;
            }
            p->optionBits = (p->optionBits & ~8) | ((enable & 1) << 3);
            break;
        case 4:
            if ((((u32) (p->optionBits) << 27) >> 31) == enable) {
                return;
            }
            if (enable != 0) {
                *(volatile u16 *) REG_DISP3DCNT      = (*(volatile u16 *) REG_DISP3DCNT & ~0x3000) | 0x4;
                *(volatile u16 *) REG_ALPHA_TEST_REF = 1;
            } else {
                *(volatile u16 *) REG_DISP3DCNT = *(volatile u16 *) REG_DISP3DCNT & 0xcffb;
            }
            p->optionBits = (p->optionBits & ~0x10) | ((enable & 1) << 4);
            break;
        case 5:
            p->unk_1CE = enable;
            break;
        case 6:
            p->unk_1DE = enable;
            break;
        case 7:
            p->unk_1EE = enable;
            break;
        case 8:
            p->unk_1FE = enable;
            break;
    }
    return;
}
