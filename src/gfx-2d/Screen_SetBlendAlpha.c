/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

typedef struct {
    u16 a;
    u8 pad2[6];
    u16 b;
    u8 padA[0x16];
} Blend;

extern Blend data_0213d92c[];
extern s32 gScreen;

/* Sets the blend coefficients firstCoeff and secondCoeff (0 to 16) of the current screen in the BLDALPHA register. */
void Screen_SetBlendAlpha(s32 firstCoeff, s32 secondCoeff) {
    data_0213d92c[gScreen].a                           = firstCoeff << 8;
    data_0213d92c[gScreen].b                           = secondCoeff << 8;
    *(volatile u16 *) (REG_BLDALPHA + (gScreen << 12)) = firstCoeff | (secondCoeff << 8);
}
